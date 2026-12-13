#pragma once

#include <memory>

#include "Ability.h"
#include "AbilityKind.h"

class AbilityFactory {
public:
	std::unique_ptr<Ability> create(AbilityKind kind) const;
};
