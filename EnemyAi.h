#pragma once

#include <set>

#include "AbilityContext.h"
#include "AbilityUse.h"
#include "CellPosition.h"
#include "Field.h"
#include "PathFinder.h"
#include "Robot.h"

class EnemyAi {
public:
	CellPosition chooseMove(const Robot& bot, const CellPosition& player_position,
							const Field& field,
							const std::set<CellPosition>& blocked) const;

	AbilityUse chooseAbility(const Robot& bot,
							 const CellPosition& player_position,
							 const AbilityContext& context) const;

private:
	CellPosition bestTeleportCell(const Robot& bot, const CellPosition& goal,
								  const AbilityContext& context) const;

	PathFinder path_finder_;
};
