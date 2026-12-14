#include "AbilityFactory.h"

#include "AreaStrikeAbility.h"
#include "HealAbility.h"
#include "RangedStrikeAbility.h"
#include "TeleportAbility.h"

std::unique_ptr<Ability> AbilityFactory::create(AbilityKind kind) const {
	switch (kind) {
		case AbilityKind::kAreaStrike:
			return std::make_unique<AreaStrikeAbility>();
		case AbilityKind::kRangedStrike:
			return std::make_unique<RangedStrikeAbility>();
		case AbilityKind::kHeal:
			return std::make_unique<HealAbility>();
		case AbilityKind::kTeleport:
			return std::make_unique<TeleportAbility>();
	}
	return nullptr;
}
