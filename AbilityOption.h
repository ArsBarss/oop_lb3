#pragma once

#include <string>

#include "AbilityKind.h"

struct AbilityOption {
	bool is_upgrade = false;
	AbilityKind kind = AbilityKind::kAreaStrike;
	std::string text;
};
