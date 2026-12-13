#pragma once

#include "TurnStatus.h"

class AttackBoostStatus : public TurnStatus {
public:
	AttackBoostStatus(int turns, int bonus);

	StatusKind kind() const override { return StatusKind::kAttackBoost; }
	std::string name() const override { return "Attack boost"; }

	int attackBonus() const override { return bonus_; }
	int onTurnEnd() override;

private:
	int bonus_;
};
