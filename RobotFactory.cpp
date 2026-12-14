#include "RobotFactory.h"

#include <algorithm>

#include "constants.h"

RobotFactory::RobotFactory(CellPosition top_left, int spawn_interval)
	: top_left_(top_left),
	  spawn_interval_(std::max(1, spawn_interval)),
	  turns_until_spawn_(std::max(1, spawn_interval)) {}

bool RobotFactory::occupies(const CellPosition& position) const {
	const int dr = position.row - top_left_.row;
	const int dc = position.col - top_left_.col;
	return dr >= 0 && dr < game::kFactorySize && dc >= 0 &&
		   dc < game::kFactorySize;
}

bool RobotFactory::tick() {
	--turns_until_spawn_;
	if (turns_until_spawn_ <= 0) {
		turns_until_spawn_ = spawn_interval_;
		return true;
	}
	return false;
}

bool RobotFactory::findSpawnCell(const Field& field,
								 const std::set<CellPosition>& occupied,
								 CellPosition& spawn_cell) const {
	for (int row = top_left_.row - 1; row <= top_left_.row + game::kFactorySize;
		 ++row) {
		for (int col = top_left_.col - 1;
			 col <= top_left_.col + game::kFactorySize; ++col) {
			const CellPosition candidate{row, col};
			if (!occupies(candidate) && field.isPassable(candidate) &&
				occupied.count(candidate) == 0) {
				spawn_cell = candidate;
				return true;
			}
		}
	}
	return false;
}

Robot RobotFactory::createEnemy(const CellPosition& spawn_position,
								const std::string& name,
								RandomGenerator& random) const {
	Robot enemy(spawn_position, true, game::kEnemyMaxHealth,
				game::kEnemyAttack, game::kEnemyMaxEnergy,
				game::kEnemyRequiredExperience, game::kEnemyVision,
				game::kEnemySpeed, name);
	AbilityKind kind = AbilityKind::kHeal;
	if (random.nextInt(0, 1) == 1) {
		kind = AbilityKind::kTeleport;
	}
	enemy.abilities().add(ability_factory_.create(kind));
	return enemy;
}
