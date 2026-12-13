#pragma once

#include <memory>

#include "RandomGenerator.h"
#include "Status.h"
#include "StatusKind.h"

class StatusFactory {
public:
	std::unique_ptr<Status> create(StatusKind kind,
								   RandomGenerator& random) const;
	StatusKind randomCellStatusKind(RandomGenerator& random) const;
};
