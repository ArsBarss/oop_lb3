#pragma once
#include "Layout.h"

#include <vector>

#include "Cell.h"
#include "CellPosition.h"
#include "RandomGenerator.h"
#include "StatusKind.h"

class Field {
public:
	explicit Field(const Layout& map);

	int width() const { return width_; }
	int height() const { return height_; }
	CellPosition factoryTopLeft() const { return factory_top_left_; }

	bool isInside(const CellPosition& position) const;
	bool isWall(const CellPosition& position) const;
	bool isFactory(const CellPosition& position) const;
	bool isExplored(const CellPosition& position) const;
	bool isPassable(const CellPosition& position) const;
	int difficulty(const CellPosition& position) const;
	Cell::Type type(const CellPosition& position) const;

	void markExplored(const CellPosition& position);

	bool hasStatuses(const CellPosition& position) const;
	std::vector<StatusKind> triggerStatuses(const CellPosition& position,
											RandomGenerator& random);


private:
	friend class SnapshotCodec;
	Field(int width, int height);

	void validateSize() const;

	int width_;
	int height_;
	CellPosition factory_top_left_;
	std::vector<std::vector<Cell>> cells_;
};
