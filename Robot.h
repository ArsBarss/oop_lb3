#pragma once

#include <memory>
#include <string>

#include "AbilityCollection.h"
#include "CellPosition.h"
#include "InteractionResult.h"
#include "Inventory.h"
#include "Status.h"
#include "StatusCollection.h"

class Robot {
public:
	Robot(CellPosition position, bool is_enemy, int max_health, int attack,
		  int max_energy, int required_experience, int vision, int speed,
		  std::string name);

	int health() const { return health_; }
	int maxHealth() const { return max_health_; }
	int attack() const { return attack_ + statuses_.attackBonus(); }
	int energy() const { return energy_; }
	int maxEnergy() const { return max_energy_; }
	int experience() const { return experience_; }
	int requiredExperience() const { return required_experience_; }
	int rank() const { return rank_; }
	int vision() const { return vision_; }
	int speed() const { return speed_; }

	bool isEnemy() const { return is_enemy_; }
	bool isAlive() const { return health_ > 0; }

	const std::string& name() const { return name_; }
	CellPosition position() const { return position_; }

	void prepareForNextLevel(CellPosition start, bool keep) {
		position_ = start;
		energy_ = max_energy_;
		if (!keep) statuses_ = StatusCollection{};
	}
	void setPosition(const CellPosition& position) { position_ = position; }

	int takeDamage(int amount);
	int heal(int amount);
	bool spendEnergy(int amount);
	void restoreEnergy(int amount);
	void gainExperience(int amount);

	InteractionResult interact(Robot& other);

	int strike(Robot& target, int damage);

	AbilityCollection& abilities() { return abilities_; }
	const AbilityCollection& abilities() const { return abilities_; }
	const StatusCollection& statuses() const { return statuses_; }

	std::string addStatus(std::unique_ptr<Status> status);
	void notifyAbilityBlocked() { statuses_.notifyAbilityBlocked(); }
	int endTurnStatuses();

	bool hasInventory() const { return inventory_ != nullptr; }
	Inventory& inventory();
	const Inventory& inventory() const;

	int pendingAbilityChoices() const { return pending_ability_choices_; }
	void grantAbilityChoice() { ++pending_ability_choices_; }
	void consumeAbilityChoice();

private:
	friend class SnapshotCodec;

	void applyRankBonus();

	int health_ = 1;
	int max_health_ = 1;
	int attack_ = 1;
	int energy_ = 0;
	int max_energy_ = 1;
	int experience_ = 0;
	int required_experience_ = 1;
	int rank_ = 1;
	int vision_ = 1;
	int speed_ = 1;
	int pending_ability_choices_ = 0;
	bool is_enemy_ = false;
	std::string name_;
	CellPosition position_;
	AbilityCollection abilities_;
	StatusCollection statuses_;
	std::unique_ptr<Inventory> inventory_;
};
