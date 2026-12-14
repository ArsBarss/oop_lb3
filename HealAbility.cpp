#include "HealAbility.h"

#include "AbilityContext.h"
#include "Robot.h"
#include "ShieldStatus.h"
#include "constants.h"

HealAbility::HealAbility() : amount_(game::kHealAbilityAmount) {}

std::string HealAbility::description() const {
	return "restores " + std::to_string(amount_) +
		   " HP; the excess over max HP becomes a shield";
}

std::string HealAbility::upgradeDescription() const {
	if (!canUpgrade()) {
		return "";
	}
	return "healing " + std::to_string(amount_) + " -> " +
		   std::to_string(amount_ + game::kHealAbilityUpgrade);
}

bool HealAbility::canUpgrade() const {
	return amount_ < game::kHealAbilityMaxAmount;
}

void HealAbility::upgrade() {
	if (canUpgrade()) {
		amount_ += game::kHealAbilityUpgrade;
	}
}

int HealAbility::energyCost() const { return game::kHealAbilityEnergyCost; }

InteractionResult HealAbility::use(AbilityContext& context,
								   const CellPosition&) {
	Robot& user = context.user();
	const int excess = user.heal(amount_);

	InteractionResult result;
	result.success = true;
	result.healed = amount_ - excess;
	result.message = user.name() + " uses " + name() + ": +" +
					 std::to_string(result.healed) + " HP.";
	if (excess > 0) {
		user.addStatus(std::make_unique<ShieldStatus>(excess));
		result.message += " Shield +" + std::to_string(excess) + ".";
	}
	return result;
}

int HealAbility::upgradeCount() const {
	return (amount_ - game::kHealAbilityAmount) / game::kHealAbilityUpgrade;
}
