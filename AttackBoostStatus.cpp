#include "AttackBoostStatus.h"

#include <algorithm>

AttackBoostStatus::AttackBoostStatus(int turns, int bonus)
	: TurnStatus(turns), bonus_(std::max(bonus, 0)) {}

int AttackBoostStatus::onTurnEnd() {
	spendTurn();
	return 0;
}
