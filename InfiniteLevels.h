#pragma once
#include "Layout.h"
#include "RandomGenerator.h"
#include <algorithm>
class InfiniteLevels {
public:
	bool hasNext(int) const { return true; }
	Layout next(int index, RandomGenerator& rng) const {
		Layout map;
		map.rows.assign(12, std::string(12, '#'));
		std::vector<CellPosition> cells;
		for (int r = 1; r <= 10; ++r) {
			for (int c = 1; c <= 10; ++c) {
				if (r >= 9 && c >= 9) map.rows[r][c] = 'F';
				else if (r == 1 && c == 1) map.rows[r][c] = 'A';
				else {
					cells.push_back({r,c});
					map.rows[r][c] = ".234"[rng.nextInt(0,3)];
				}
			}
		}
		for (std::size_t i = cells.size(); i > 1; --i)
			std::swap(cells[i-1], cells[rng.nextIndex(i)]);
		int enemies = 3 + std::min(index, 5);
		int effects = 15 + std::min(index, 30) * 2;
		for (int i = 0; i < enemies + effects; ++i) {
			auto pos = cells[i];
			map.rows[pos.row][pos.col] = i < enemies ? 'E' : "sobhi"[rng.nextInt(0,4)];
		}
		for (int i = enemies + effects; i < enemies + effects + 8; ++i) {
			auto pos = cells[i];
			char& tile = map.rows[pos.row][pos.col];
			char previous = tile;
			tile = '#';
			try { map.validate(); }
			catch (const std::runtime_error&) { tile = previous; }
		}
		map.validate();
		return map;
	}
};
