#include "CombatLog.h"

#include "constants.h"

void CombatLog::add(const std::string& message, bool success) {
	if (message.empty()) {
		return;
	}
	events_.push_back({success ? 2 : 8, message});
	entries_.push_back(message);
	if (entries_.size() > game::kCombatLogSize) {
		entries_.erase(entries_.begin());
	}
}
