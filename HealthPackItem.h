#pragma once

#include "Item.h"

class HealthPackItem : public Item {
public:
	ItemKind kind() const override { return ItemKind::kHealthPack; }
	std::string name() const override { return "Health pack"; }
	std::string description() const override;
	InteractionResult use(Robot& user) override;
};
