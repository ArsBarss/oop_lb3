#pragma once
#include "Event.h"

#include <string>
#include <vector>

class CombatLog {
public:
	void add(const std::string& message, bool success = true);
	std::vector<Event> drain() {
		std::vector<Event> result;
		result.swap(events_);
		return result;
	}

	const std::vector<std::string>& entries() const { return entries_; }

private:
	friend class SnapshotCodec;

	std::vector<Event> events_;
	std::vector<std::string> entries_;
};
