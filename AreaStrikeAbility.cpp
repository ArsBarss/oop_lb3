#include "AreaStrikeAbility.h"

#include <vector>

#include "AbilityContext.h"
#include "OverloadStatus.h"
#include "Robot.h"
#include "constants.h"

AreaStrikeAbility::AreaStrikeAbility() : radius_(game::kAreaStrikeRadius) {}

std::string AreaStrikeAbility::description() const {
	return "damages everyone within " + std::to_string(radius_) + " cell(s) by " +
		   std::to_string(game::kAreaStrikeDamage) + " and overloads them";
}

std::string AreaStrikeAbility::upgradeDescription() const {
	if (!canUpgrade()) {
		return "";
	}
	return "radius " + std::to_string(radius_) + " -> " +
		   std::to_string(radius_ + 1);
}

bool AreaStrikeAbility::canUpgrade() const {
	return radius_ < game::kAreaStrikeMaxRadius;
}

void AreaStrikeAbility::upgrade() {
	if (canUpgrade()) {
		++radius_;
	}
}

int AreaStrikeAbility::energyCost() const { return game::kAreaStrikeEnergyCost; }

InteractionResult AreaStrikeAbility::use(AbilityContext& context,
										 const CellPosition&) {
	Robot& user = context.user();
	InteractionResult result;
	const std::vector<Robot*> targets =
		context.robotsAround(user.position(), radius_);
	if (targets.empty()) {
		result.message = "Nobody is within " + std::to_string(radius_) +
						 " cell(s) of " + user.name() + ".";
		return result;
	}

	result.success = true;
	result.message = user.name() + " uses " + name() + ":";
	for (Robot* target : targets) {
		const int dealt = user.strike(*target, game::kAreaStrikeDamage);
		result.damage += dealt;
		result.message += " " + target->name() + " -" + std::to_string(dealt);
		if (target->isAlive()) {
			target->addStatus(std::make_unique<OverloadStatus>());
		} else {
			result.message += " (destroyed)";
		}
		result.message += ";";
	}
	return result;
}

int AreaStrikeAbility::upgradeCount() const {
	return radius_ - game::kAreaStrikeRadius;
}
