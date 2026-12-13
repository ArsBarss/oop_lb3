#pragma once

#include "Level.h"
#include "Rules.h"

struct MatchState {
	int index;
	bool ability_used;
	Rules rules;
	Level level;
};
