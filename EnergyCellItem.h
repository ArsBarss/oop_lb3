#pragma once

#include "Item.h"

class EnergyCellItem : public Item {
public:
	ItemKind kind() const override { return ItemKind::kEnergyCell; }
	std::string name() const override { return "Energy cell"; }
	std::string description() const override;
	InteractionResult use(Robot& user) override;
};
