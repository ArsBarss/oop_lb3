#include "ShieldStatus.h"

#include <algorithm>

ShieldStatus::ShieldStatus(int amount) : amount_(std::max(amount, 0)) {}

int ShieldStatus::absorbDamage(int damage) {
	const int absorbed = std::min(amount_, damage);
	amount_ -= absorbed;
	return damage - absorbed;
}
