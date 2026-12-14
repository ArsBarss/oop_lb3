#include "ActionProcessor.h"

#include <string>
#include <vector>

#include "constants.h"

InteractionResult ActionProcessor::resolveInteraction(Robot& actor,
											  Robot& target) const {
	return actor.interact(target);
}

MoveResult ActionProcessor::makeBlockedResult(const std::string& message) const {
	MoveResult result;
	result.message = message;
	return result;
}

MoveResult ActionProcessor::moveRobot(Robot& robot,
								   const CellPosition& destination,
								   const Field& field,
								   const std::set<CellPosition>& blocked) const {
	if (robot.statuses().blocksMovement()) {
		return makeBlockedResult(robot.name() + " is slowed and cannot move.");
	}
	if (!field.isPassable(destination)) {
		return makeBlockedResult("Target cell is not passable.");
	}
	if (destination == robot.position()) {
		return makeBlockedResult("Robot is already in this cell.");
	}
	if (blocked.count(destination) > 0) {
		return makeBlockedResult("Target cell is occupied.");
	}
	if (robot.energy() < game::kMoveEnergyCost) {
		return makeBlockedResult("Not enough energy to move.");
	}

	const std::vector<CellPosition> path =
		path_finder_.findPath(robot.position(), destination, field, blocked);
	if (path.empty()) {
		return makeBlockedResult("Path is blocked.");
	}

	const int total_cost = path_finder_.pathCost(path, field);
	if (total_cost > robot.speed()) {
		return makeBlockedResult(
			"Target is too far for current speed (" +
					   std::to_string(total_cost) + " > " +
					   std::to_string(robot.speed()) + ").");
	}

	robot.spendEnergy(game::kMoveEnergyCost);
	robot.setPosition(destination);

	MoveResult result;
	result.moved = true;
	result.message = robot.name() + " moved to (" +
					 std::to_string(destination.row) + ", " +
					 std::to_string(destination.col) + ").";
	return result;
}

InteractionResult ActionProcessor::useAbility(AbilityContext& context,
											  std::size_t index,
											  const CellPosition& target) const {
	Robot& user = context.user();
	InteractionResult result;
	if (index >= user.abilities().size()) {
		result.message = "There is no such ability.";
		return result;
	}
	Ability& ability = user.abilities().at(index);

	if (user.statuses().blocksAbilities()) {
		user.notifyAbilityBlocked();
		result.message = user.name() + " is overloaded: " + ability.name() +
						 " failed.";
		return result;
	}
	if (user.energy() < ability.energyCost()) {
		result.message = "Not enough energy for " + ability.name() + ".";
		return result;
	}

	result = ability.use(context, target);
	if (result.success) {
		user.spendEnergy(ability.energyCost());
	}
	return result;
}

InteractionResult ActionProcessor::useItem(Robot& user,
										   std::size_t index) const {
	InteractionResult result;
	if (!user.hasInventory() || index >= user.inventory().size()) {
		result.message = "There is no such item.";
		return result;
	}
	return user.inventory().take(index)->use(user);
}
