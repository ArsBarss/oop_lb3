#include "VisibilitySystem.h"

#include <cstdlib>

bool VisibilitySystem::hasLineOfSight(const CellPosition& from,
									  const CellPosition& to,
									  const Field& field) const {
	int x0 = from.col;
	int y0 = from.row;
	const int x1 = to.col;
	const int y1 = to.row;

	const int dx = std::abs(x1 - x0);
	const int dy = std::abs(y1 - y0);
	const int sx = (x0 < x1) ? 1 : -1;
	const int sy = (y0 < y1) ? 1 : -1;
	int err = dx - dy;

	while (true) {
		const bool is_endpoint = (x0 == from.col && y0 == from.row) ||
								 (x0 == x1 && y0 == y1);
		if (!is_endpoint && field.isWall({y0, x0})) {
			return false;
		}
		if (x0 == x1 && y0 == y1) {
			break;
		}
		const int e2 = 2 * err;
		if (e2 > -dy) {
			err -= dy;
			x0 += sx;
		}
		if (e2 < dx) {
			err += dx;
			y0 += sy;
		}
	}
	return true;
}

bool VisibilitySystem::isVisible(const CellPosition& from,
								 const CellPosition& to, int range,
								 const Field& field) const {
	if (from.manhattanDistanceTo(to) > range) {
		return false;
	}
	return hasLineOfSight(from, to, field);
}

void VisibilitySystem::revealVisibleCells(const CellPosition& from, int range,
										  Field& field) const {
	for (int dr = -range; dr <= range; ++dr) {
		for (int dc = -range; dc <= range; ++dc) {
			const CellPosition position{from.row + dr, from.col + dc};
			if (field.isInside(position) &&
				isVisible(from, position, range, field)) {
				field.markExplored(position);
			}
		}
	}
}
