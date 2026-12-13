#include "ItemFactory.h"

#include "AttackBoosterItem.h"
#include "EnergyCellItem.h"
#include "HealthPackItem.h"
#include "constants.h"

std::unique_ptr<Item> ItemFactory::create(ItemKind kind) const {
	switch (kind) {
		case ItemKind::kHealthPack:
			return std::make_unique<HealthPackItem>();
		case ItemKind::kEnergyCell:
			return std::make_unique<EnergyCellItem>();
		case ItemKind::kAttackBooster:
			return std::make_unique<AttackBoosterItem>();
	}
	return nullptr;
}

ItemKind ItemFactory::randomKind(RandomGenerator& random) const {
	switch (random.nextInt(0, game::kItemKindCount - 1)) {
		case 0:
			return ItemKind::kHealthPack;
		case 1:
			return ItemKind::kEnergyCell;
		default:
			return ItemKind::kAttackBooster;
	}
}
