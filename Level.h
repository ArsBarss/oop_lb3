#pragma once

#include <set>
#include <string>
#include <vector>

#include "AbilityFactory.h"
#include "AbilityOption.h"
#include "ActionProcessor.h"
#include "CombatLog.h"
#include "EnemyAi.h"
#include "Field.h"
#include "RandomGenerator.h"
#include "Robot.h"
#include "RobotFactory.h"
#include "StatusFactory.h"
#include "VisibilitySystem.h"

class Level {
public:
	Level(int seed, const Layout& map, RandomGenerator random, int bonus);
	void reset(const Layout& map, int bonus, bool keep);
	RandomGenerator& random() { return random_; }
	void randomStatus();
	void log(const std::string& text, bool ok = true) { combat_log_.add(text,ok); }
	std::vector<Event> drain() { return combat_log_.drain(); }

	bool movePlayer(const CellPosition& destination);
	bool usePlayerAbility(std::size_t index, const CellPosition& target);
	bool usePlayerItem(std::size_t index);

	std::vector<AbilityOption> abilityOptions() const;
	bool chooseAbilityOption(std::size_t index);
	void dismissAbilityChoice();

	void advanceEnemyTurn();
	void endTurn();

	bool isVictory() const;
	bool isDefeat() const;
	bool isFinished() const;

	int turn() const { return turn_; }
	int seed() const { return seed_; }

	const Field& field() const { return field_; }
	const Robot& player() const { return player_; }
	const std::vector<Robot>& enemies() const { return enemies_; }

	std::size_t allyCount() const;

	const CombatLog& combatLog() const { return combat_log_; }

private:
	friend class SnapshotCodec;
	Level(int seed, Field field, Robot player);

	std::set<CellPosition> occupiedPositions() const;
	std::set<CellPosition> occupiedPositionsExcept(const Robot& self) const;
	Robot* findEnemyAt(const CellPosition& position);
	std::string nextEnemyName();

	AbilityContext makeContext(Robot& user);
	void enterCell(Robot& robot);
	void useEnemyAbilities(Robot& enemy);
	void applyTurnEndStatuses(Robot& robot);
	void addEnemy(const RobotFactory& factory, const CellPosition& position);

	int bonus_ = 0;
	void removeDefeatedEnemies();
	void attackPlayer(Robot& enemy);
	void processFactories();
	bool trySpawnEnemy(const RobotFactory& factory);

	int seed_;
	int turn_;
	int enemy_counter_ = 0;
	Field field_;
	Robot player_;
	std::vector<Robot> enemies_;
	std::vector<RobotFactory> factories_;
	CombatLog combat_log_;
	RandomGenerator random_;
	StatusFactory status_factory_;
	AbilityFactory ability_factory_;

	ActionProcessor action_processor_;
	EnemyAi enemy_ai_;
	VisibilitySystem visibility_;
};
