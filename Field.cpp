#include "Field.h"

#include <stdexcept>
#include <vector>

#include "StatusFactory.h"
#include "constants.h"

Field::Field(const Layout& map) : width_(game::kMapWidth), height_(game::kMapHeight),
	factory_top_left_{height_-3,width_-3} {
	validateSize();
	cells_.resize(height_);
	for (int row = 0; row < height_; ++row) {
		for (int col = 0; col < width_; ++col) {
			char tile = map.rows.at(row).at(col);
			auto type = Cell::Type::kEmpty;
			if (tile == '#') type = Cell::Type::kWall;
			if (tile == 'F') type = Cell::Type::kFactory;
			int cost = tile >= '2' && tile <= '4' ? tile - '0' : 1;
			Cell cell({row,col},type,cost);
			auto index = std::string("sobhi").find(tile);
			const StatusKind effects[] = {StatusKind::kSlow, StatusKind::kOverload,
				StatusKind::kBurning, StatusKind::kShield, StatusKind::kItemPickup};
			if (index != std::string::npos) cell.addStatusKind(effects[index]);
			cells_[row].push_back(cell);
		}
	}
}

void Field::validateSize() const {
	if (width_ < game::kMinFieldSize || width_ > game::kMaxFieldSize) {
		throw std::invalid_argument("Field width is out of allowed range");
	}
	if (height_ < game::kMinFieldSize || height_ > game::kMaxFieldSize) {
		throw std::invalid_argument("Field height is out of allowed range");
	}
}

bool Field::isInside(const CellPosition& position) const {
	return position.row >= 0 && position.row < height_ &&
		   position.col >= 0 && position.col < width_;
}

bool Field::isWall(const CellPosition& position) const {
	if (!isInside(position)) {
		return true;
	}
	return cells_[position.row][position.col].isWall();
}

bool Field::isFactory(const CellPosition& position) const {
	if (!isInside(position)) {
		return false;
	}
	return cells_[position.row][position.col].isFactory();
}

bool Field::isExplored(const CellPosition& position) const {
	if (!isInside(position)) {
		return false;
	}
	return cells_[position.row][position.col].explored();
}

bool Field::isPassable(const CellPosition& position) const {
	if (!isInside(position)) {
		return false;
	}
	return cells_[position.row][position.col].isPassable();
}

int Field::difficulty(const CellPosition& position) const {
	if (!isInside(position)) {
		return game::kMaxCellDifficulty;
	}
	return cells_[position.row][position.col].difficulty();
}

Cell::Type Field::type(const CellPosition& position) const {
	if (!isInside(position)) {
		return Cell::Type::kWall;
	}
	return cells_[position.row][position.col].type();
}

void Field::markExplored(const CellPosition& position) {
	if (isInside(position)) {
		cells_[position.row][position.col].markExplored();
	}
}

bool Field::hasStatuses(const CellPosition& position) const {
	if (!isInside(position)) {
		return false;
	}
	return cells_[position.row][position.col].hasStatuses();
}

std::vector<StatusKind> Field::triggerStatuses(const CellPosition& position,
											   RandomGenerator& random) {
	if (!isInside(position)) {
		return {};
	}
	Cell& cell = cells_[position.row][position.col];
	std::vector<StatusKind> kinds = cell.statusKinds();
	cell.removeRandomStatusKind(random);
	return kinds;
}


Field::Field(int width, int height)
	: width_(width), height_(height), factory_top_left_{height - 3, width - 3} {
	validateSize();
	cells_.resize(height_);
}
