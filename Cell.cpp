#include "Cell.h"

#include <algorithm>

#include "constants.h"

void Cell::setDifficulty(int value) {
	difficulty_ = std::clamp(value, game::kMinCellDifficulty,
							 game::kMaxCellDifficulty);
}
void Cell::removeRandomStatusKind(RandomGenerator& random) {
	if (status_kinds_.empty()) {
		return;
	}
	const std::size_t index = random.nextIndex(status_kinds_.size());
	status_kinds_.erase(status_kinds_.begin() + index);
}

void Cell::addStatusKind(StatusKind kind) {
	if (static_cast<int>(status_kinds_.size()) < game::kMaxCellStatuses) {
		status_kinds_.push_back(kind);
	}
}
