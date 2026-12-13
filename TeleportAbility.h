#pragma once

#include "Ability.h"

class TeleportAbility : public Ability {
public:
	TeleportAbility();

	AbilityKind kind() const override { return AbilityKind::kTeleport; }
	std::string name() const override { return "Teleport"; }
	std::string description() const override;
	std::string upgradeDescription() const override;
	int upgradeCount() const override;
	bool canUpgrade() const override;
	void upgrade() override;

	int energyCost() const override { return energy_cost_; }
	bool requiresTarget() const override { return true; }

	InteractionResult use(AbilityContext& context,
						  const CellPosition& target) override;

private:
	int energy_cost_;
};
