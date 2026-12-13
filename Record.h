#pragma once
#include "Layout.h"
struct Record {
	int mode = 1;
	int difficulty = 0;
	int seed = 0;
	int view = 1;
	std::vector<Layout> maps;
};
