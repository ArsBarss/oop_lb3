#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Ability.h"
#include "AbilityFactory.h"
#include "AbilityOption.h"

class AbilityCollection {
public:
	void add(std::unique_ptr<Ability> ability);

	std::size_t size() const { return abilities_.size(); }
	bool has(AbilityKind kind) const;

	Ability& at(std::size_t index);
	const Ability& at(std::size_t index) const;

	std::vector<AbilityOption> options(const AbilityFactory& factory) const;

	std::string apply(const AbilityOption& option, const AbilityFactory& factory);

private:
	Ability* find(AbilityKind kind) const;

	std::vector<std::unique_ptr<Ability>> abilities_;
};
