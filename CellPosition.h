#pragma once

#include <algorithm>
#include <cstdlib>

struct CellPosition {
	int row = 0;
	int col = 0;

	bool operator==(const CellPosition& other) const {
		return row == other.row && col == other.col;
	}
	bool operator!=(const CellPosition& other) const {
		return !(*this == other);
	}
	bool operator<(const CellPosition& other) const {
		return row < other.row || (row == other.row && col < other.col);
	}

	int manhattanDistanceTo(const CellPosition& other) const {
		return std::abs(row - other.row) + std::abs(col - other.col);
	}

	int chebyshevDistanceTo(const CellPosition& other) const {
		return std::max(std::abs(row - other.row), std::abs(col - other.col));
	}
};
