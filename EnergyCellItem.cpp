#include "EnergyCellItem.h"

#include "Robot.h"
#include "constants.h"

std::string EnergyCellItem::description() const {
	return "restores " + std::to_string(game::kEnergyItemAmount) + " MP";
}

InteractionResult EnergyCellItem::use(Robot& user) {
	user.restoreEnergy(game::kEnergyItemAmount);
	InteractionResult result;
	result.success = true;
	result.message = user.name() + " uses " + name() + ": " + description() + ".";
	return result;
}
