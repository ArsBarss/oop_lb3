#pragma once

#include "Ability.h"

class HealAbility : public Ability {
public:
	HealAbility();

	AbilityKind kind() const override { return AbilityKind::kHeal; }
	std::string name() const override { return "Heal"; }
	std::string description() const override;
	std::string upgradeDescription() const override;
	int upgradeCount() const override;
	bool canUpgrade() const override;
	void upgrade() override;

	int energyCost() const override;
	bool requiresTarget() const override { return false; }

	InteractionResult use(AbilityContext& context,
						  const CellPosition& target) override;

private:
	int amount_;
};
