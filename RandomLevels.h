#pragma once
#include "InfiniteLevels.h"
template<int Count>
class RandomLevels : public InfiniteLevels {
	static_assert(Count > 0);
public:
	bool hasNext(int index) const { return index < Count; }
};
