#pragma once
#include <vector>
#include <string>
#include <stdexcept>
#include <queue>
#include "CellPosition.h"
#include "constants.h"

struct Layout {
	std::vector<std::string> rows;
	CellPosition start;
	std::vector<CellPosition> enemies;

	void validate() {
		const int size = game::kMapWidth;
		if (rows.size() != size) throw std::runtime_error("Expected 12 rows");
		enemies.clear();
		int players = 0;
		for (int r = 0; r < size; ++r) {
			if (rows[r].size() != size) throw std::runtime_error("Invalid map width");
			for (int c = 0; c < size; ++c) {
				char tile = rows[r][c];
				bool factory = r >= size-3 && c >= size-3 && r < size-1 && c < size-1;
				if (std::string("#.AEF234sobhi").find(tile) == std::string::npos ||
					(tile == 'F') != factory) throw std::runtime_error("Invalid tile or factory");
				if (tile == 'A') {
					start = {r,c};
					++players;
				}
				if (tile == 'E') enemies.push_back({r,c});
			}
		}
		if (players != 1 || enemies.empty() || enemies.size() > game::kMaxEnemiesOnField)
			throw std::runtime_error("Invalid robot count");
		auto visited = rows;
		std::queue<CellPosition> pending;
		pending.push(start);
		while (!pending.empty()) {
			auto pos = pending.front();
			pending.pop();
			int r = pos.row, c = pos.col;
			if (r < 0 || c < 0 || r >= size || c >= size ||
				visited[r][c] == '#' || visited[r][c] == 'F') continue;
			visited[r][c] = '#';
			pending.push({r+1,c});
			pending.push({r-1,c});
			pending.push({r,c+1});
			pending.push({r,c-1});
		}
		for (auto pos : enemies)
			if (visited[pos.row][pos.col] == 'E') throw std::runtime_error("Unreachable enemy");
	}
};
