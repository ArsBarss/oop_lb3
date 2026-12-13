#pragma once

#include "CellPosition.h"
#include "Field.h"

class VisibilitySystem {
public:
	bool isVisible(const CellPosition& from, const CellPosition& to, int range,
				   const Field& field) const;

	void revealVisibleCells(const CellPosition& from, int range,
							Field& field) const;

private:
	bool hasLineOfSight(const CellPosition& from, const CellPosition& to,
						const Field& field) const;
};
