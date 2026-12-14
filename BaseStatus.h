#pragma once

#include <string>

#include "Status.h"

class BaseStatus : public Status {
public:
	bool blocksMovement() const override { return false; }
	bool blocksAbilities() const override { return false; }
	int attackBonus() const override { return 0; }
	void onAbilityBlocked() override {}
	int absorbDamage(int damage) override { return damage; }
	int onTurnEnd() override { return 0; }
	std::string onApply(Robot&) override { return ""; }
};
