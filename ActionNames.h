#pragma once

#include <array>
#include <string_view>

#include "Action.h"

class ActionNames {
public:
	std::string_view name(Action action) const {
		return names_.at(static_cast<unsigned>(action));
	}

	Action parse(std::string_view name) const {
		for (unsigned i = 1; i < names_.size(); ++i) {
			if (names_[i] == name) {
				return static_cast<Action>(i);
			}
		}
		return Action::kInvalid;
	}

private:
	const std::array<std::string_view, 14> names_{
		"", "up", "down", "left", "right", "pass", "go", "use", "item",
		"view", "save", "load", "menu", "choose"
	};
};
