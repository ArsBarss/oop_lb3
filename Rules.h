#pragma once
#include "RandomGenerator.h"
#include <array>
#include <algorithm>
#include <string>
class Rules {
public:
	Rules(int difficulty, RandomGenerator& random) : difficulty_(difficulty) {
		std::array<int, 4> order{0, 1, 2, 3};
		for (int i = 0; i < difficulty * 2; ++i) {
			std::swap(order[i], order[random.nextInt(i, 3)]);
			active_[order[i]] = true;
		}
	}
	Rules(int difficulty, int mask) : difficulty_(difficulty) {
		for (unsigned i = 0; i < active_.size(); ++i) {
			active_[i] = (mask & (1 << i)) != 0;
		}
	}
	int mask() const {
		int result = 0;
		for (unsigned i = 0; i < active_.size(); ++i) {
			if (active_[i]) {
				result |= 1 << i;
			}
		}
		return result;
	}
	bool limit() const { return active_[0]; }
	bool status() const { return active_[1]; }
	bool keep() const { return active_[2]; }
	bool noUpgrade() const { return active_[3]; }
	int enemyBonus() const { return difficulty_; }
	std::string describe() const {
		std::string result = "Difficulty " + std::to_string(difficulty_);
		if (limit()) result += " | one ability";
		if (status()) result += " | random status";
		if (keep()) result += " | keep statuses";
		if (noUpgrade()) result += " | no upgrades";
		return result;
	}
private:
	int difficulty_;
	std::array<bool, 4> active_{};
};
