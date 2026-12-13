#pragma once

#include <cstddef>
#include <random>

class RandomGenerator {
public:
	explicit RandomGenerator(unsigned int seed) : engine_(seed) {}

	int nextInt(int min, int max);

	std::size_t nextIndex(std::size_t size);

private:
	friend class SnapshotCodec;

	std::mt19937 engine_;
};
