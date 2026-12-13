#pragma once

#include <set>
#include <vector>

#include "CellPosition.h"
#include "Field.h"

class PathFinder {
public:
	std::vector<CellPosition> findPath(
		const CellPosition& start, const CellPosition& goal, const Field& field,
		const std::set<CellPosition>& blocked) const;

	int pathCost(const std::vector<CellPosition>& path,
				 const Field& field) const;

	CellPosition farthestWithinBudget(const std::vector<CellPosition>& path,
									  const Field& field, int budget) const;
};
