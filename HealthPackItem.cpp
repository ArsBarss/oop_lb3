#include "HealthPackItem.h"

#include "Robot.h"
#include "constants.h"

std::string HealthPackItem::description() const {
	return "restores " + std::to_string(game::kHealItemAmount) + " HP";
}

InteractionResult HealthPackItem::use(Robot& user) {
	const int healed = game::kHealItemAmount - user.heal(game::kHealItemAmount);
	InteractionResult result;
	result.success = true;
	result.healed = healed;
	result.message = user.name() + " uses " + name() + ": +" +
					 std::to_string(healed) + " HP.";
	return result;
}
