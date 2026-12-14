#pragma once

#include "Item.h"

class AttackBoosterItem : public Item {
public:
	ItemKind kind() const override { return ItemKind::kAttackBooster; }
	std::string name() const override { return "Attack booster"; }
	std::string description() const override;
	InteractionResult use(Robot& user) override;
};
