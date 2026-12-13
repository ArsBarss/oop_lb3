#pragma once

#include "TurnStatus.h"

class SlowStatus : public TurnStatus {
public:
	explicit SlowStatus(int turns, bool fresh = true);

	StatusKind kind() const override { return StatusKind::kSlow; }
	std::string name() const override { return "Slow"; }

	bool blocksMovement() const override { return !fresh_; }
	int onTurnEnd() override;

private:
	bool fresh_ = true;
};
