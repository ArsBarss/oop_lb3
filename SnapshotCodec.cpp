#include "SnapshotCodec.h"

#include <iomanip>
#include <istream>
#include <locale>
#include <sstream>
#include <ostream>
#include <stdexcept>

#include "AttackBoostStatus.h"
#include "BurningStatus.h"
#include "ItemFactory.h"
#include "OverloadStatus.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"

void SnapshotCodec::expect(std::istream& input, const char* section) const {
	std::string tag;
	if (!(input >> tag) || tag != section) {
		throw std::runtime_error(std::string("Expected section ") + section);
	}
}

int SnapshotCodec::number(std::istream& input, int minimum, int maximum, const char* label) const {
	int value;
	if (!(input >> value) || value < minimum || value > maximum) {
		throw std::runtime_error(std::string("Invalid ") + label);
	}
	return value;
}

void SnapshotCodec::write(std::ostream& output, const Session& session) const {
	const Level& level = session.level();
	output << "match " << session.number() - 1 << ' ' << session.abilityUsed() << ' '
		   << session.rules().mask() << ' ' << level.turn_ << ' ' << level.enemy_counter_ << '\n';
	output << "rng " << level.random_.engine_ << '\n';
	writeField(output, level.field_);
	output << "factory " << level.factories_.at(0).turns_until_spawn_ << '\n';

	writeRobot(output, level.player_);
	output << "enemies " << level.enemies_.size() << '\n';
	for (const auto& enemy : level.enemies_) {
		writeRobot(output, enemy);
	}

	output << "messages " << level.combat_log_.entries_.size() << '\n';
	for (const auto& entry : level.combat_log_.entries_) {
		output << std::quoted(entry) << '\n';
	}
}

MatchState SnapshotCodec::read(std::istream& input, int seed, int difficulty) const {
	expect(input, "match");
	const int index = number(input, 0, 10000000, "level index");
	const bool used = number(input, 0, 1, "ability flag") != 0;
	const int mask = number(input, 0, 15, "modifier mask");
	const Rules rules(difficulty, mask);
	if (rules.limit() + rules.keep() + rules.status() + rules.noUpgrade() != difficulty * 2) {
		throw std::runtime_error("Modifier count does not match difficulty");
	}
	const int turn = number(input, 1, 1000000000, "turn");
	const int enemy_counter = number(input, 1, 1000000000, "enemy counter");
	expect(input, "rng");
	RandomGenerator random(0);
	std::string engine_state;
	std::getline(input, engine_state);
	std::istringstream engine_input(engine_state);
	engine_input.imbue(std::locale::classic());
	bool nonzero = false;
	for (std::size_t i = 0; i < std::mt19937::state_size; ++i) {
		unsigned long long word;
		if (!(engine_input >> word) || word > std::mt19937::max()) {
			throw std::runtime_error("Invalid random engine word");
		}
		nonzero = nonzero || word != 0;
	}
	number(engine_input, 0, std::mt19937::state_size, "random engine index");
	engine_input >> std::ws;
	if (!nonzero || !engine_input.eof()) {
		throw std::runtime_error("Invalid random engine state");
	}
	std::istringstream engine_restore(engine_state);
	engine_restore.imbue(std::locale::classic());
	if (!(engine_restore >> random.engine_)) {
		throw std::runtime_error("Cannot restore random engine");
	}

	Field field = readField(input);
	expect(input, "factory");
	const int countdown = number(input, 1, game::kFactorySpawnInterval, "factory countdown");
	Robot player = readRobot(input, false);
	Level level(seed, std::move(field), std::move(player));
	level.turn_ = turn;
	level.enemy_counter_ = enemy_counter;
	level.bonus_ = index + difficulty;
	level.random_ = std::move(random);
	level.factories_.emplace_back(level.field_.factoryTopLeft(), game::kFactorySpawnInterval);
	level.factories_.back().turns_until_spawn_ = countdown;

	std::set<CellPosition> positions;
	std::set<std::string> names;
	positions.insert(level.player_.position());
	if (!level.field_.isPassable(level.player_.position())) {
		throw std::runtime_error("Invalid player position");
	}

	expect(input, "enemies");
	const int enemies = number(input, 1, game::kMaxEnemiesOnField, "enemy count");
	for (int i = 0; i < enemies; ++i) {
		Robot enemy = readRobot(input, true);
		if (!level.field_.isPassable(enemy.position()) ||
			!positions.insert(enemy.position()).second || !names.insert(enemy.name()).second) {
			throw std::runtime_error("Duplicate or invalid enemy position or name");
		}
		const auto suffix = enemy.name().substr(5);
		if (std::stoll(suffix) > enemy_counter) {
			throw std::runtime_error("Enemy number exceeds counter");
		}
		level.enemies_.push_back(std::move(enemy));
	}

	expect(input, "messages");
	const int messages = number(input, 0, game::kCombatLogSize, "message count");
	for (int i = 0; i < messages; ++i) {
		std::string message;
		input >> std::ws;
		if (input.peek() != '"' || !(input >> std::quoted(message)) || message.size() > 4096 ||
			message.find_first_of("\r\n\033") != std::string::npos) {
			throw std::runtime_error("Invalid combat message");
		}
		level.combat_log_.entries_.push_back(std::move(message));
	}
	return {index, used, rules, std::move(level)};
}

void SnapshotCodec::writeField(std::ostream& output, const Field& field) const {
	output << "field " << field.width_ << ' ' << field.height_ << '\n';
	for (const auto& row : field.cells_) {
		for (const auto& cell : row) {
			output << static_cast<int>(cell.type()) << ' ' << cell.difficulty() << ' '
				   << cell.explored() << ' ' << cell.statusKinds().size();
			for (StatusKind kind : cell.statusKinds()) {
				output << ' ' << static_cast<int>(kind);
			}
			output << '\n';
		}
	}
}

Field SnapshotCodec::readField(std::istream& input) const {
	expect(input, "field");
	const int width = number(input, game::kMapWidth, game::kMapWidth, "field width");
	const int height = number(input, game::kMapHeight, game::kMapHeight, "field height");
	Field field(width, height);
	for (int row = 0; row < height; ++row) {
		for (int col = 0; col < width; ++col) {
			const auto type = static_cast<Cell::Type>(number(input, 0, 2, "cell type"));
			const int cost = number(input, game::kMinCellDifficulty, game::kMaxCellDifficulty, "cell cost");
			const bool seen = number(input, 0, 1, "visibility flag") != 0;
			const bool factory = row >= height - 3 && row < height - 1 &&
								 col >= width - 3 && col < width - 1;
			if ((type == Cell::Type::kFactory) != factory) {
				throw std::runtime_error("Invalid factory footprint");
			}
			Cell cell({row, col}, type, cost);
			if (seen) {
				cell.markExplored();
			}
			const int count = number(input, 0, cell.isPassable() ? game::kMaxCellStatuses : 0,
									 "cell status count");
			for (int i = 0; i < count; ++i) {
				const auto kind = static_cast<StatusKind>(number(input, 0, 5, "cell status kind"));
				if (kind == StatusKind::kAttackBoost) {
					throw std::runtime_error("Invalid cell status");
				}
				cell.addStatusKind(kind);
			}
			field.cells_[row].push_back(std::move(cell));
		}
	}
	return field;
}

void SnapshotCodec::writeRobot(std::ostream& output, const Robot& robot) const {
	output << "robot " << robot.name_ << ' ' << robot.position_.row << ' ' << robot.position_.col
		   << ' ' << robot.health_ << ' ' << robot.energy_ << ' ' << robot.experience_ << ' '
		   << robot.rank_ << ' ' << robot.pending_ability_choices_ << '\n';
	output << "abilities " << robot.abilities_.size() << '\n';
	for (std::size_t i = 0; i < robot.abilities_.size(); ++i) {
		const auto& ability = robot.abilities_.at(i);
		output << static_cast<int>(ability.kind()) << ' ' << ability.upgradeCount() << '\n';
	}

	output << "statuses " << robot.statuses_.statuses_.size() << '\n';
	for (const auto& status : robot.statuses_.statuses_) {
		writeStatus(output, *status);
	}
	if (robot.inventory_) {
		output << "inventory " << robot.inventory_->size();
		for (std::size_t i = 0; i < robot.inventory_->size(); ++i) {
			output << ' ' << static_cast<int>(robot.inventory_->at(i).kind());
		}
		output << '\n';
	}
}

Robot SnapshotCodec::readRobot(std::istream& input, bool enemy) const {
	expect(input, "robot");
	std::string name;
	if (!(input >> name) ||
		(!enemy && name != "PLAYER1") ||
		(enemy && (name.compare(0, 5, "ENEMY") != 0 || name.size() < 6 ||
			name.size() > 15 || name[5] == '0' || name.find_first_not_of("0123456789", 5) != std::string::npos))) {
		throw std::runtime_error("Invalid robot name");
	}

	const CellPosition position{number(input, 0, game::kMapHeight - 1, "robot row"),
								number(input, 0, game::kMapWidth - 1, "robot column")};
	const int health = number(input, 1, 1000000000, "health");
	const int energy = number(input, 0, 1000000000, "energy");
	const int experience = number(input, 0, 1000000000, "experience");
	const int rank = number(input, 1, 10000001, "rank");
	const int choices = number(input, 0, enemy ? 0 : rank, "pending choice count");
	// Максимумы выводятся из ранга по тем же правилам, что при Robot::applyRankBonus.
	const int steps = rank - 1;
	const int max_health = (enemy ? game::kEnemyMaxHealth : game::kPlayerMaxHealth) +
						   steps * game::kMaxHealthBonusPerRank;
	const int max_energy = (enemy ? game::kEnemyMaxEnergy : game::kPlayerMaxEnergy) +
						   steps * game::kMaxEnergyBonusPerRank;
	const int attack = (enemy ? game::kEnemyAttack : game::kPlayerAttack) +
					   steps * game::kAttackBonusPerRank;
	const int required = (enemy ? game::kEnemyRequiredExperience : game::kPlayerRequiredExperience) +
						 steps * game::kRequiredExperienceStep;
	if (health > max_health || energy > max_energy || experience >= required) {
		throw std::runtime_error("Robot statistics exceed rank limits");
	}
	Robot robot(position, enemy, max_health, attack, max_energy, required,
				enemy ? game::kEnemyVision : game::kPlayerVision,
				enemy ? game::kEnemySpeed : game::kPlayerSpeed, name);
	robot.rank_ = rank;
	robot.health_ = health;
	robot.energy_ = energy;
	robot.experience_ = experience;
	robot.pending_ability_choices_ = choices;

	expect(input, "abilities");
	const int abilities = number(input, enemy ? 1 : 0, enemy ? 1 : game::kAbilityKindCount,
								 "ability count");
	if (!enemy && abilities == 0 && choices == 0) {
		throw std::runtime_error("Missing initial ability choice");
	}
	for (int i = 0; i < abilities; ++i) {
		const auto kind = static_cast<AbilityKind>(number(input, 0, game::kAbilityKindCount - 1, "ability kind"));
		const int upgrades = number(input, 0, enemy ? 0 : 3, "upgrade count");
		if (robot.abilities_.has(kind) ||
			(enemy && kind != AbilityKind::kHeal && kind != AbilityKind::kTeleport)) {
			throw std::runtime_error("Unexpected or duplicate ability");
		}
		auto ability = AbilityFactory{}.create(kind);
		for (int step = 0; step < upgrades; ++step) {
			if (!ability->canUpgrade()) {
				throw std::runtime_error("Too many ability upgrades");
			}
			ability->upgrade();
		}
		robot.abilities_.add(std::move(ability));
	}

	expect(input, "statuses");
	const int statuses = number(input, 0, 5, "active status count");
	std::set<StatusKind> kinds;
	for (int i = 0; i < statuses; ++i) {
		auto status = readStatus(input);
		if (!kinds.insert(status->kind()).second) {
			throw std::runtime_error("Duplicate active status");
		}
		robot.statuses_.add(std::move(status));
	}

	if (robot.inventory_) {
		expect(input, "inventory");
		const int items = number(input, 0, 1000000, "inventory size");
		for (int i = 0; i < items; ++i) {
			const auto kind = static_cast<ItemKind>(number(input, 0, game::kItemKindCount - 1, "item kind"));
			robot.inventory_->add(ItemFactory{}.create(kind));
		}
	}
	return robot;
}

void SnapshotCodec::writeStatus(std::ostream& output, const Status& status) const {
	int extra = 0;
	switch (status.kind()) {
		case StatusKind::kSlow: extra = status.blocksMovement() ? 0 : 1; break;
		case StatusKind::kAttackBoost: extra = status.attackBonus(); break;
		case StatusKind::kBurning:
			extra = dynamic_cast<const BurningStatus&>(status).damagePerTurn();
			break;
		default: break;
	}
	output << static_cast<int>(status.kind()) << ' ' << status.magnitude() << ' ' << extra << '\n';
}

std::unique_ptr<Status> SnapshotCodec::readStatus(std::istream& input) const {
	const auto kind = static_cast<StatusKind>(number(input, 0, 4, "active status kind"));
	const int amount = number(input, 1, 1000000000, "status value");
	switch (kind) {
		case StatusKind::kSlow:
			return std::make_unique<SlowStatus>(amount, number(input, 0, 1, "fresh slow flag") != 0);
		case StatusKind::kOverload:
			number(input, 0, 0, "overload parameter");
			if (amount != 1) {
				throw std::runtime_error("Invalid overload");
			}
			return std::make_unique<OverloadStatus>();
		case StatusKind::kBurning:
			return std::make_unique<BurningStatus>(amount,
				number(input, game::kBurningDamage, game::kBurningDamage, "burn damage"));
		case StatusKind::kShield:
			number(input, 0, 0, "shield parameter");
			return std::make_unique<ShieldStatus>(amount);
		case StatusKind::kAttackBoost:
			return std::make_unique<AttackBoostStatus>(amount,
				number(input, game::kAttackBoostAmount, game::kAttackBoostAmount, "attack boost"));
		default:
			throw std::runtime_error("Invalid active status");
	}
}
