#pragma once

#include "TurnStatus.h"

class BurningStatus : public TurnStatus {
public:
	BurningStatus(int turns, int damage_per_turn);

	StatusKind kind() const override { return StatusKind::kBurning; }
	std::string name() const override { return "Burning"; }

	int damagePerTurn() const { return damage_per_turn_; }
	int onTurnEnd() override;

private:
	int damage_per_turn_;
};
