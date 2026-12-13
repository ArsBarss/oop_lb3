#include "TeleportAbility.h"

#include <algorithm>

#include "AbilityContext.h"
#include "Robot.h"
#include "constants.h"

TeleportAbility::TeleportAbility() : energy_cost_(game::kTeleportEnergyCost) {}

std::string TeleportAbility::description() const {
	return "moves to a free cell within " + std::to_string(game::kTeleportRange) +
		   " cells";
}

std::string TeleportAbility::upgradeDescription() const {
	if (!canUpgrade()) {
		return "";
	}
	return "cost " + std::to_string(energy_cost_) + " -> " +
		   std::to_string(std::max(game::kTeleportMinEnergyCost,
								   energy_cost_ - game::kTeleportCostReduction));
}

bool TeleportAbility::canUpgrade() const {
	return energy_cost_ > game::kTeleportMinEnergyCost;
}

void TeleportAbility::upgrade() {
	if (canUpgrade()) {
		energy_cost_ = std::max(game::kTeleportMinEnergyCost,
								energy_cost_ - game::kTeleportCostReduction);
	}
}

InteractionResult TeleportAbility::use(AbilityContext& context,
									   const CellPosition& target) {
	Robot& user = context.user();
	InteractionResult result;
	if (user.position().chebyshevDistanceTo(target) > game::kTeleportRange) {
		result.message = "Target is farther than " +
						 std::to_string(game::kTeleportRange) + " cells.";
		return result;
	}
	if (target == user.position()) {
		result.message = "Robot is already in this cell.";
		return result;
	}
	if (!context.field().isPassable(target)) {
		result.message = "Target cell is not passable.";
		return result;
	}
	if (context.robotAt(target) != nullptr) {
		result.message = "Target cell is occupied.";
		return result;
	}

	user.setPosition(target);
	result.success = true;
	result.message = user.name() + " teleports to (" +
					 std::to_string(target.row) + ", " +
					 std::to_string(target.col) + ").";
	return result;
}

int TeleportAbility::upgradeCount() const {
	return (game::kTeleportEnergyCost - energy_cost_) / game::kTeleportCostReduction;
}
