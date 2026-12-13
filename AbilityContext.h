#pragma once

#include <vector>

#include "CellPosition.h"
#include "Field.h"

class Robot;

class AbilityContext {
public:
	AbilityContext(Robot& user, const Field& field, std::vector<Robot*> robots);

	Robot& user() const { return user_; }
	const Field& field() const { return field_; }

	Robot* robotAt(const CellPosition& position) const;

	std::vector<Robot*> robotsAround(const CellPosition& center,
									 int radius) const;

private:
	Robot& user_;
	const Field& field_;
	std::vector<Robot*> robots_;
};
