#include "AbilityCollection.h"

#include "constants.h"

void AbilityCollection::add(std::unique_ptr<Ability> ability) {
	if (ability != nullptr && !has(ability->kind())) {
		abilities_.push_back(std::move(ability));
	}
}

Ability* AbilityCollection::find(AbilityKind kind) const {
	for (const std::unique_ptr<Ability>& ability : abilities_) {
		if (ability->kind() == kind) {
			return ability.get();
		}
	}
	return nullptr;
}

bool AbilityCollection::has(AbilityKind kind) const {
	return find(kind) != nullptr;
}

Ability& AbilityCollection::at(std::size_t index) {
	return *abilities_.at(index);
}

const Ability& AbilityCollection::at(std::size_t index) const {
	return *abilities_.at(index);
}

std::vector<AbilityOption> AbilityCollection::options(
	const AbilityFactory& factory) const {
	std::vector<AbilityOption> result;
	for (int i = 0; i < game::kAbilityKindCount; ++i) {
		const AbilityKind kind = static_cast<AbilityKind>(i);
		const Ability* owned = find(kind);
		AbilityOption option;
		option.kind = kind;
		if (owned == nullptr) {
			const std::unique_ptr<Ability> sample = factory.create(kind);
			option.text = "Learn " + sample->name() + " (cost " +
						  std::to_string(sample->energyCost()) + " MP): " +
						  sample->description();
			result.push_back(option);
		} else if (owned->canUpgrade()) {
			option.is_upgrade = true;
			option.text = "Upgrade " + owned->name() + ": " +
						  owned->upgradeDescription();
			result.push_back(option);
		}
	}
	return result;
}

std::string AbilityCollection::apply(const AbilityOption& option,
									 const AbilityFactory& factory) {
	if (option.is_upgrade) {
		Ability* ability = find(option.kind);
		if (ability == nullptr || !ability->canUpgrade()) {
			return "";
		}
		ability->upgrade();
		return "Upgraded " + ability->name() + ".";
	}
	if (has(option.kind)) {
		return "";
	}
	std::unique_ptr<Ability> ability = factory.create(option.kind);
	const std::string name = ability->name();
	add(std::move(ability));
	return "Learned " + name + ".";
}
