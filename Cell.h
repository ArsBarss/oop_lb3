#pragma once

#include <vector>

#include "CellPosition.h"
#include "RandomGenerator.h"
#include "StatusKind.h"
#include "constants.h"

class Cell {
public:
	enum class Type { kEmpty, kWall, kFactory };

	Cell() = default;
	Cell(CellPosition position, Type type, int difficulty)
		: position_(position), type_(type) {
		setDifficulty(difficulty);
	}

	CellPosition position() const { return position_; }
	Type type() const { return type_; }
	int difficulty() const { return difficulty_; }
	bool explored() const { return explored_; }
	const std::vector<StatusKind>& statusKinds() const { return status_kinds_; }
	bool hasStatuses() const { return !status_kinds_.empty(); }

	bool isWall() const { return type_ == Type::kWall; }
	bool isFactory() const { return type_ == Type::kFactory; }
	bool isPassable() const { return !isWall() && !isFactory(); }

	void setType(Type type) { type_ = type; }
	void setDifficulty(int value);
	void markExplored() { explored_ = true; }
	void addStatusKind(StatusKind kind);
	void removeRandomStatusKind(RandomGenerator& random);

private:
	CellPosition position_;
	Type type_ = Type::kEmpty;
	int difficulty_ = game::kMinCellDifficulty;
	bool explored_ = false;
	std::vector<StatusKind> status_kinds_;
};
