#pragma once

#include "BaseStatus.h"

class OverloadStatus : public BaseStatus {
public:
	StatusKind kind() const override { return StatusKind::kOverload; }
	std::string name() const override { return "Overload"; }
	int magnitude() const override { return 1; }
	void stack(int) override {}
	bool isExpired() const override { return spent_; }

	bool blocksAbilities() const override { return true; }
	void onAbilityBlocked() override { spent_ = true; }

private:
	bool spent_ = false;
};
