#include "StatusFactory.h"

#include "AttackBoostStatus.h"
#include "BurningStatus.h"
#include "ItemFactory.h"
#include "ItemPickupStatus.h"
#include "OverloadStatus.h"
#include "ShieldStatus.h"
#include "SlowStatus.h"
#include "constants.h"

std::unique_ptr<Status> StatusFactory::create(StatusKind kind,
											  RandomGenerator& random) const {
	switch (kind) {
		case StatusKind::kSlow:
			return std::make_unique<SlowStatus>(game::kSlowTurns);
		case StatusKind::kOverload:
			return std::make_unique<OverloadStatus>();
		case StatusKind::kBurning:
			return std::make_unique<BurningStatus>(game::kBurningTurns,
												   game::kBurningDamage);
		case StatusKind::kShield:
			return std::make_unique<ShieldStatus>(game::kShieldAmount);
		case StatusKind::kAttackBoost:
			return std::make_unique<AttackBoostStatus>(
				game::kAttackBoostTurns, game::kAttackBoostAmount);
		case StatusKind::kItemPickup:
			return std::make_unique<ItemPickupStatus>(
				ItemFactory().randomKind(random));
	}
	return nullptr;
}

StatusKind StatusFactory::randomCellStatusKind(RandomGenerator& random) const {
	switch (random.nextInt(0, game::kCellStatusKindCount - 1)) {
		case 0:
			return StatusKind::kSlow;
		case 1:
			return StatusKind::kOverload;
		case 2:
			return StatusKind::kBurning;
		case 3:
			return StatusKind::kShield;
		default:
			return StatusKind::kItemPickup;
	}
}
