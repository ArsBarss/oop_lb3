#pragma once

#include <set>
#include <string>

#include "CellPosition.h"
#include "AbilityFactory.h"
#include "Field.h"
#include "RandomGenerator.h"
#include "Robot.h"

class RobotFactory {
public:
	RobotFactory(CellPosition top_left, int spawn_interval);


	bool occupies(const CellPosition& position) const;

	bool tick();

	bool findSpawnCell(const Field& field, const std::set<CellPosition>& occupied,
					   CellPosition& spawn_cell) const;

	Robot createEnemy(const CellPosition& spawn_position,
					  const std::string& name, RandomGenerator& random) const;

private:
	friend class SnapshotCodec;

	CellPosition top_left_;
	int spawn_interval_;
	int turns_until_spawn_;
	AbilityFactory ability_factory_;
};
