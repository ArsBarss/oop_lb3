#pragma once

#include <string>

struct InteractionResult {
	bool success = false;
	int damage = 0;
	int healed = 0;
	std::string message;
};
