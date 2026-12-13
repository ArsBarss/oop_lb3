#pragma once
#include "Layout.h"
#include "RandomGenerator.h"
class FileLevels {
public:
	explicit FileLevels(std::vector<Layout> maps) : maps_(std::move(maps)) {}
	bool hasNext(int index) const { return index < static_cast<int>(maps_.size()); }
	Layout next(int index, RandomGenerator&) const { return maps_.at(index); }
private:
	std::vector<Layout> maps_;
};
