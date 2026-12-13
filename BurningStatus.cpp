#include "BurningStatus.h"

#include <algorithm>

BurningStatus::BurningStatus(int turns, int damage_per_turn)
	: TurnStatus(turns), damage_per_turn_(std::max(damage_per_turn, 1)) {}

int BurningStatus::onTurnEnd() {
	spendTurn();
	return damage_per_turn_;
}
