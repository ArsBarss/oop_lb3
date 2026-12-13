#pragma once

#include <iosfwd>

#include "MatchState.h"
#include "Session.h"

class SnapshotCodec {
public:
	void write(std::ostream& output, const Session& session) const;
	MatchState read(std::istream& input, int seed, int difficulty) const;

private:
	void writeField(std::ostream& output, const Field& field) const;
	Field readField(std::istream& input) const;
	void writeRobot(std::ostream& output, const Robot& robot) const;
	Robot readRobot(std::istream& input, bool enemy) const;
	void writeStatus(std::ostream& output, const Status& status) const;
	std::unique_ptr<Status> readStatus(std::istream& input) const;

	void expect(std::istream& input, const char* section) const;
	int number(std::istream& input, int minimum, int maximum, const char* label) const;
};
