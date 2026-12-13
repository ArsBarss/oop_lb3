#include "Level.h"

#include "constants.h"

Level::Level(int seed, const Layout& map, RandomGenerator random, int bonus)
	: seed_(seed),
	  turn_(1),
	  field_(map),
	  player_(map.start,
			  false, game::kPlayerMaxHealth, game::kPlayerAttack,
			  game::kPlayerMaxEnergy, game::kPlayerRequiredExperience,
			  game::kPlayerVision, game::kPlayerSpeed, "PLAYER1"),
	  random_(std::move(random)) {
	player_.grantAbilityChoice();
	reset(map,bonus,false);
}

void Level::randomStatus() {
	auto kind = status_factory_.randomCellStatusKind(random_);
	auto status = status_factory_.create(kind,random_);
	log("Turn effect: " + status->name());
	log(player_.addStatus(std::move(status)));
}

void Level::reset(const Layout& map, int bonus, bool keep) {
	field_ = Field(map);
	bonus_ = bonus;
	player_.prepareForNextLevel(map.start,keep);
	enemies_.clear();
	factories_.clear();
	factories_.emplace_back(field_.factoryTopLeft(),game::kFactorySpawnInterval);
	for (auto pos : map.enemies) addEnemy(factories_.front(),pos);
	visibility_.revealVisibleCells(player_.position(),player_.vision(),field_);
}

std::size_t Level::allyCount() const { return player_.isAlive() ? 1 : 0; }

AbilityContext Level::makeContext(Robot& user) {
	std::vector<Robot*> robots;
	if (player_.isAlive()) {
		robots.push_back(&player_);
	}
	for (Robot& enemy : enemies_) {
		if (enemy.isAlive()) {
			robots.push_back(&enemy);
		}
	}
	return AbilityContext(user, field_, std::move(robots));
}

void Level::enterCell(Robot& robot) {
	for (StatusKind kind :
		 field_.triggerStatuses(robot.position(), random_)) {
		std::unique_ptr<Status> status = status_factory_.create(kind, random_);
		if (robot.hasInventory() || kind != StatusKind::kItemPickup) {
			combat_log_.add(robot.name() + " is affected by " + status->name() +
							".");
		}
		combat_log_.add(robot.addStatus(std::move(status)));
	}
}

void Level::applyTurnEndStatuses(Robot& robot) {
	const int damage = robot.endTurnStatuses();
	if (damage > 0) {
		combat_log_.add(robot.name() + " takes " + std::to_string(damage) +
						" damage from statuses.");
	}
}

void Level::addEnemy(const RobotFactory& factory, const CellPosition& position) {
	enemies_.push_back(factory.createEnemy(position, nextEnemyName(), random_));
	Robot& enemy = enemies_.back();
	for (int i = 0; i < bonus_; ++i) enemy.gainExperience(enemy.requiredExperience());
}

std::vector<AbilityOption> Level::abilityOptions() const {
	return player_.abilities().options(ability_factory_);
}

bool Level::chooseAbilityOption(std::size_t index) {
	const std::vector<AbilityOption> options = abilityOptions();
	if (index >= options.size() || player_.pendingAbilityChoices() == 0) {
		return false;
	}
	combat_log_.add(
		player_.abilities().apply(options[index], ability_factory_));
	player_.consumeAbilityChoice();
	return true;
}

void Level::dismissAbilityChoice() { player_.consumeAbilityChoice(); }

bool Level::usePlayerAbility(std::size_t index, const CellPosition& target) {
	if (!player_.isAlive()) {
		return false;
	}
	AbilityContext context = makeContext(player_);
	const CellPosition before = player_.position();
	const InteractionResult result =
		action_processor_.useAbility(context, index, target);
	combat_log_.add(result.message,result.success);
	if (player_.position() != before) {
		enterCell(player_);
		visibility_.revealVisibleCells(player_.position(), player_.vision(),
									   field_);
	}
	removeDefeatedEnemies();
	return result.success;
}

bool Level::usePlayerItem(std::size_t index) {
	if (!player_.isAlive()) {
		return false;
	}
	const InteractionResult result = action_processor_.useItem(player_, index);
	combat_log_.add(result.message,result.success);
	return result.success;
}

void Level::useEnemyAbilities(Robot& enemy) {
	while (true) {
		AbilityContext context = makeContext(enemy);
		const AbilityUse choice =
			enemy_ai_.chooseAbility(enemy, player_.position(), context);
		if (!choice.valid) {
			return;
		}
		const CellPosition before = enemy.position();
		const InteractionResult result =
			action_processor_.useAbility(context, choice.index, choice.target);
		combat_log_.add(result.message,result.success);
		if (!result.success) {
			return;
		}
		if (enemy.position() != before) {
			enterCell(enemy);
		}
	}
}

std::set<CellPosition> Level::occupiedPositions() const {
	std::set<CellPosition> occupied;
	if (player_.isAlive()) {
		occupied.insert(player_.position());
	}
	for (const Robot& enemy : enemies_) {
		if (enemy.isAlive()) {
			occupied.insert(enemy.position());
		}
	}
	return occupied;
}

std::set<CellPosition> Level::occupiedPositionsExcept(const Robot& self) const {
	std::set<CellPosition> occupied = occupiedPositions();
	occupied.erase(self.position());
	return occupied;
}

Robot* Level::findEnemyAt(const CellPosition& position) {
	for (Robot& enemy : enemies_) {
		if (enemy.isAlive() && enemy.position() == position) {
			return &enemy;
		}
	}
	return nullptr;
}

std::string Level::nextEnemyName() {
	++enemy_counter_;
	return "ENEMY" + std::to_string(enemy_counter_);
}

bool Level::movePlayer(const CellPosition& destination) {
	if (!player_.isAlive()) {
		return false;
	}
	if (!field_.isInside(destination)) {
		combat_log_.add("Destination is out of field.",false);
		return false;
	}

	Robot* enemy = findEnemyAt(destination);
	if (enemy != nullptr) {
		if (player_.position().manhattanDistanceTo(destination) != 1) {
			combat_log_.add("Enemy is too far to attack.",false);
			return false;
		}
		const InteractionResult result =
			action_processor_.resolveInteraction(player_, *enemy);
		combat_log_.add(result.message,result.success);
		removeDefeatedEnemies();
		return result.success;
	}

	const MoveResult move = action_processor_.moveRobot(
		player_, destination, field_, occupiedPositionsExcept(player_));
	combat_log_.add(move.message,move.moved);
	if (move.moved) {
		enterCell(player_);
		visibility_.revealVisibleCells(player_.position(), player_.vision(),
									   field_);
	}
	return move.moved;
}

void Level::removeDefeatedEnemies() {
	std::size_t i = 0;
	while (i < enemies_.size()) {
		if (enemies_[i].isAlive()) {
			++i;
		} else {
			enemies_.erase(enemies_.begin() + i);
		}
	}
}

void Level::attackPlayer(Robot& enemy) {
	const InteractionResult result = action_processor_.resolveInteraction(enemy, player_);
	combat_log_.add(result.message,result.success);
	if (!player_.isAlive()) {
		combat_log_.add("The player robot was destroyed!");
	}
}

void Level::advanceEnemyTurn() {
	for (Robot& enemy : enemies_) {
		if (!player_.isAlive()) {
			return;
		}
		useEnemyAbilities(enemy);
		if (enemy.position().manhattanDistanceTo(player_.position()) == 1) {
			attackPlayer(enemy);
			continue;
		}

		const std::set<CellPosition> blocked = occupiedPositionsExcept(enemy);
		const CellPosition target =
			enemy_ai_.chooseMove(enemy, player_.position(), field_, blocked);
		if (target == enemy.position()) {
			continue;
		}
		const MoveResult move =
			action_processor_.moveRobot(enemy, target, field_, blocked);
		combat_log_.add(move.message,move.moved);
		if (move.moved) {
			enterCell(enemy);
		}
	}
}

bool Level::trySpawnEnemy(const RobotFactory& factory) {
	if (enemies_.size() >= static_cast<std::size_t>(game::kMaxEnemiesOnField)) {
		return false;
	}
	CellPosition spawn_cell;
	if (!factory.findSpawnCell(field_, occupiedPositions(), spawn_cell)) {
		return false;
	}
	addEnemy(factory, spawn_cell);
	combat_log_.add("Factory spawned " + enemies_.back().name() + " at (" +
					std::to_string(spawn_cell.row) + ", " +
					std::to_string(spawn_cell.col) + ").");
	return true;
}

void Level::processFactories() {
	for (RobotFactory& factory : factories_) {
		if (factory.tick()) {
			trySpawnEnemy(factory);
		}
	}
}

void Level::endTurn() {
	++turn_;
	player_.restoreEnergy(game::kPlayerEnergyRestorePerTurn);
	for (Robot& enemy : enemies_) {
		enemy.restoreEnergy(game::kEnemyEnergyRestorePerTurn);
	}
	applyTurnEndStatuses(player_);
	for (Robot& enemy : enemies_) {
		applyTurnEndStatuses(enemy);
	}
	removeDefeatedEnemies();
	if (!isFinished()) processFactories();
}

bool Level::isVictory() const { return enemies_.empty(); }

bool Level::isDefeat() const { return !player_.isAlive(); }

bool Level::isFinished() const { return isVictory() || isDefeat(); }

Level::Level(int seed, Field field, Robot player)
	: seed_(seed),
	  turn_(1),
	  field_(std::move(field)),
	  player_(std::move(player)),
	  random_(0) {}
