#pragma once

#include <cstddef>
#include <set>

#include "AbilityContext.h"
#include "InteractionResult.h"
#include "CellPosition.h"
#include "Field.h"
#include "MoveResult.h"
#include "PathFinder.h"
#include "Robot.h"

class ActionProcessor {
public:
	InteractionResult resolveInteraction(Robot& actor, Robot& target) const;

	MoveResult moveRobot(Robot& robot, const CellPosition& destination,
						 const Field& field,
						 const std::set<CellPosition>& blocked) const;

	InteractionResult useAbility(AbilityContext& context, std::size_t index,
								 const CellPosition& target) const;

	InteractionResult useItem(Robot& user, std::size_t index) const;

private:
	MoveResult makeBlockedResult(const std::string& message) const;

	PathFinder path_finder_;
};
