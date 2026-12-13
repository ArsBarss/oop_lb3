#pragma once

#include <algorithm>

#include "BaseStatus.h"

class TurnStatus : public BaseStatus {
public:
	explicit TurnStatus(int turns) : turns_(std::max(turns, 1)) {}

	int magnitude() const override { return turns_; }
	void stack(int other_magnitude) override {
		if (other_magnitude > 0) {
			turns_ += other_magnitude;
		}
	}
	bool isExpired() const override { return turns_ <= 0; }

protected:
	void spendTurn() { --turns_; }

private:
	int turns_;
};
