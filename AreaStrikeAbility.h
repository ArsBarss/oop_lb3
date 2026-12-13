#pragma once

#include "Ability.h"

class AreaStrikeAbility : public Ability {
public:
	AreaStrikeAbility();

	AbilityKind kind() const override { return AbilityKind::kAreaStrike; }
	std::string name() const override { return "Area strike"; }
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
	int radius_;
};
