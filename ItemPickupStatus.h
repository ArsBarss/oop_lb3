#pragma once

#include "ItemKind.h"
#include "BaseStatus.h"

class ItemPickupStatus : public BaseStatus {
public:
	explicit ItemPickupStatus(ItemKind item_kind) : item_kind_(item_kind) {}

	StatusKind kind() const override { return StatusKind::kItemPickup; }
	std::string name() const override { return "Item pickup"; }
	int magnitude() const override { return 1; }
	void stack(int) override {}
	bool isExpired() const override { return true; }

	std::string onApply(Robot& robot) override;

private:
	ItemKind item_kind_;
};
