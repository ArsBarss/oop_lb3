#include "SlowStatus.h"

#include <algorithm>

SlowStatus::SlowStatus(int turns, bool fresh) : TurnStatus(turns), fresh_(fresh) {}

int SlowStatus::onTurnEnd() {
	if (fresh_) {
		fresh_ = false;
	} else {
		spendTurn();
	}
	return 0;
}
