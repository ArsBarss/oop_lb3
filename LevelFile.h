#pragma once

#include <istream>
#include <stdexcept>
#include <vector>

#include "Layout.h"

class LevelFile {
public:
	std::vector<Layout> read(std::istream& input) const {
		int count;
		if (!(input >> count) || count < 1 || count > 100) {
			throw std::runtime_error("Invalid level count");
		}
		std::vector<Layout> maps(count);
		for (auto& map : maps) {
			map.rows.resize(game::kMapHeight);
			for (auto& row : map.rows) {
				if (!(input >> row)) {
					throw std::runtime_error("Incomplete level");
				}
			}
			map.validate();
		}
		return maps;
	}
};
