#pragma once

#include "BaseStatus.h"

class ShieldStatus : public BaseStatus {
public:
	explicit ShieldStatus(int amount);

	StatusKind kind() const override { return StatusKind::kShield; }
	std::string name() const override { return "Shield"; }
	int magnitude() const override { return amount_; }
	void stack(int other_magnitude) override {
		if (other_magnitude > 0) {
			amount_ += other_magnitude;
		}
	}
	bool isExpired() const override { return amount_ <= 0; }

	int absorbDamage(int damage) override;

private:
	int amount_;
};
