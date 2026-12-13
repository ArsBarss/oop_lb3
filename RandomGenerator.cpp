#include "RandomGenerator.h"

int RandomGenerator::nextInt(int min, int max) {
	std::uniform_int_distribution<int> distribution(min, max);
	return distribution(engine_);
}

std::size_t RandomGenerator::nextIndex(std::size_t size) {
	return static_cast<std::size_t>(nextInt(0, static_cast<int>(size) - 1));
}
