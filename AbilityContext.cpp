#include "AbilityContext.h"

#include <utility>

#include "Robot.h"

AbilityContext::AbilityContext(Robot& user, const Field& field,
							   std::vector<Robot*> robots)
	: user_(user), field_(field), robots_(std::move(robots)) {}

Robot* AbilityContext::robotAt(const CellPosition& position) const {
	for (Robot* robot : robots_) {
		if (robot->isAlive() && robot->position() == position) {
			return robot;
		}
	}
	return nullptr;
}

std::vector<Robot*> AbilityContext::robotsAround(const CellPosition& center,
												 int radius) const {
	std::vector<Robot*> result;
	for (Robot* robot : robots_) {
		if (robot != &user_ && robot->isAlive() &&
			robot->position().chebyshevDistanceTo(center) <= radius) {
			result.push_back(robot);
		}
	}
	return result;
}
