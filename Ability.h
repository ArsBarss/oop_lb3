#pragma once

#include <string>

#include "AbilityKind.h"
#include "CellPosition.h"
#include "InteractionResult.h"

class AbilityContext;

class Ability {
public:
	virtual ~Ability() = default;

	virtual AbilityKind kind() const = 0;
	virtual std::string name() const = 0;
	virtual std::string description() const = 0;
	virtual std::string upgradeDescription() const = 0;
	virtual int upgradeCount() const = 0;
	virtual bool canUpgrade() const = 0;
	virtual void upgrade() = 0;

	virtual int energyCost() const = 0;
	virtual bool requiresTarget() const = 0;

	virtual InteractionResult use(AbilityContext& context,
								  const CellPosition& target) = 0;
};
