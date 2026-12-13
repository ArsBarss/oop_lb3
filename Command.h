#pragma once

#include "Action.h"
#include "CellPosition.h"

struct Command {
	Action action = Action::kInvalid;
	int number = 0;
	CellPosition target{-1, -1};

	bool needsNumber() const {
		return action == Action::kUse || action == Action::kItem ||
			   action == Action::kChoose || action == Action::kView;
	}

	bool acceptsTarget() const {
		return action == Action::kUse || action == Action::kGo;
	}

	bool valid() const {
		if (action == Action::kInvalid || target.row < -10000 || target.col < -10000 ||
			target.row > 10000 || target.col > 10000) {
			return false;
		}
		if (action == Action::kView) {
			return number >= 1 && number <= 4;
		}
		return needsNumber() ? number > 0 : number == 0;
	}
};
