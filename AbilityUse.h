#pragma once

#include <cstddef>

#include "CellPosition.h"

struct AbilityUse {
	bool valid = false;
	std::size_t index = 0;
	CellPosition target;
};
