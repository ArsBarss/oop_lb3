#include "AttackBoosterItem.h"

#include "AttackBoostStatus.h"
#include "Robot.h"
#include "constants.h"

std::string AttackBoosterItem::description() const {
	return "+" + std::to_string(game::kAttackBoostAmount) + " attack for " +
		   std::to_string(game::kAttackBoostTurns) + " turns";
}

InteractionResult AttackBoosterItem::use(Robot& user) {
	user.addStatus(std::make_unique<AttackBoostStatus>(
		game::kAttackBoostTurns, game::kAttackBoostAmount));
	InteractionResult result;
	result.success = true;
	result.message = user.name() + " uses " + name() + ": " + description() + ".";
	return result;
}
