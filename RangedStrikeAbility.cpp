#include "RangedStrikeAbility.h"

#include "AbilityContext.h"
#include "BurningStatus.h"
#include "Robot.h"
#include "constants.h"

RangedStrikeAbility::RangedStrikeAbility() : damage_(game::kRangedStrikeDamage) {}

std::string RangedStrikeAbility::description() const {
	return "hits one robot within " + std::to_string(game::kRangedStrikeRange) +
		   " cells for " + std::to_string(damage_) + " and sets it on fire";
}

std::string RangedStrikeAbility::upgradeDescription() const {
	if (!canUpgrade()) {
		return "";
	}
	return "damage " + std::to_string(damage_) + " -> " +
		   std::to_string(damage_ + game::kRangedStrikeDamageUpgrade);
}

bool RangedStrikeAbility::canUpgrade() const {
	return damage_ < game::kRangedStrikeMaxDamage;
}

void RangedStrikeAbility::upgrade() {
	if (canUpgrade()) {
		damage_ += game::kRangedStrikeDamageUpgrade;
	}
}

int RangedStrikeAbility::energyCost() const {
	return game::kRangedStrikeEnergyCost;
}

InteractionResult RangedStrikeAbility::use(AbilityContext& context,
										   const CellPosition& target) {
	Robot& user = context.user();
	InteractionResult result;
	if (user.position().chebyshevDistanceTo(target) > game::kRangedStrikeRange) {
		result.message = "Target is farther than " +
						 std::to_string(game::kRangedStrikeRange) + " cells.";
		return result;
	}
	Robot* victim = context.robotAt(target);
	if (victim == nullptr || victim == &user) {
		result.message = "There is no other robot in the target cell.";
		return result;
	}

	const int dealt = user.strike(*victim, damage_);
	result.success = true;
	result.damage = dealt;
	result.message = user.name() + " uses " + name() + " on " + victim->name() +
					 " for " + std::to_string(dealt) + " damage.";
	if (victim->isAlive()) {
		victim->addStatus(std::make_unique<BurningStatus>(
			game::kBurningTurns, game::kBurningDamage));
		result.message += " " + victim->name() + " is burning.";
	} else {
		result.message += " " + victim->name() + " was destroyed!";
	}
	return result;
}

int RangedStrikeAbility::upgradeCount() const {
	return (damage_ - game::kRangedStrikeDamage) / game::kRangedStrikeDamageUpgrade;
}
