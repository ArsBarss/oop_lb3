#include "Robot.h"

#include <algorithm>
#include <stdexcept>
#include <string>
#include <utility>

#include "constants.h"

Robot::Robot(CellPosition position, bool is_enemy, int max_health, int attack,
			 int max_energy, int required_experience, int vision, int speed,
			 std::string name)
	: health_(std::max(max_health, game::kMinMaxHealth)),
	  max_health_(std::max(max_health, game::kMinMaxHealth)),
	  attack_(std::max(attack, game::kMinAttack)),
	  energy_(std::max(max_energy, game::kMinMaxEnergy)),
	  max_energy_(std::max(max_energy, game::kMinMaxEnergy)),
	  experience_(0),
	  required_experience_(std::max(required_experience, 1)),
	  rank_(1),
	  vision_(std::clamp(vision, game::kMinVision, game::kMaxVision)),
	  speed_(std::clamp(speed, game::kMinSpeed, game::kMaxSpeed)),
	  is_enemy_(is_enemy),
	  name_(std::move(name)),
	  position_(position) {
	if (!is_enemy_) {
		inventory_ = std::make_unique<Inventory>();
	}
}

int Robot::takeDamage(int amount) {
	if (amount <= 0) {
		return 0;
	}
	const int through = statuses_.absorbDamage(amount);
	const int lost = std::min(through, health_);
	health_ -= lost;
	return lost;
}

int Robot::heal(int amount) {
	if (amount <= 0 || !isAlive()) {
		return 0;
	}
	const int healed = std::min(amount, max_health_ - health_);
	health_ += healed;
	return amount - healed;
}

int Robot::strike(Robot& target, int damage) {
	const int lost = target.takeDamage(damage);
	if (!target.isAlive()) {
		gainExperience(game::kExperienceForKill);
	}
	return lost;
}

std::string Robot::addStatus(std::unique_ptr<Status> status) {
	if (status == nullptr) {
		return "";
	}
	const std::string message = status->onApply(*this);
	statuses_.add(std::move(status));
	return message;
}

int Robot::endTurnStatuses() {
	return takeDamage(statuses_.endTurn());
}

void Robot::consumeAbilityChoice() {
	if (pending_ability_choices_ > 0) {
		--pending_ability_choices_;
	}
}

bool Robot::spendEnergy(int amount) {
	if (amount <= 0) {
		return true;
	}
	if (energy_ < amount) {
		return false;
	}
	energy_ -= amount;
	return true;
}

void Robot::restoreEnergy(int amount) {
	if (amount <= 0) {
		return;
	}
	energy_ = std::min(max_energy_, energy_ + amount);
}

void Robot::applyRankBonus() {
	++rank_;
	max_health_ += game::kMaxHealthBonusPerRank;
	max_energy_ += game::kMaxEnergyBonusPerRank;
	attack_ += game::kAttackBonusPerRank;
	required_experience_ += game::kRequiredExperienceStep;
	health_ = max_health_;
	energy_ = max_energy_;
	if (!is_enemy_) {
		grantAbilityChoice();
	}
}

void Robot::gainExperience(int amount) {
	if (amount <= 0) {
		return;
	}
	experience_ += amount;
	while (experience_ >= required_experience_) {
		experience_ -= required_experience_;
		applyRankBonus();
	}
}

InteractionResult Robot::interact(Robot& other) {
	InteractionResult result;
	if (!isAlive()) {
		result.message = name_ + " is unable to act.";
		return result;
	}

	if (other.isEnemy() != is_enemy_) {
		const int damage = strike(other, std::max(1, attack() + rank_));
		result.success = true;
		result.damage = damage;
		result.message = name_ + " attacks " + other.name() + " for " +
						 std::to_string(damage) + " damage.";
		if (!other.isAlive()) {
			result.message += " " + other.name() + " was defeated!";
		}
		return result;
	}

	const int heal_amount =
		std::max(game::kHealBaseAmount,
				 rank_ * game::kHealRankBonus + game::kHealRankOffset);
	const int excess = other.heal(heal_amount);
	result.success = true;
	result.healed = heal_amount - excess;
	result.message = name_ + " heals " + other.name() + " by " +
					 std::to_string(result.healed) + ".";
	return result;
}

Inventory& Robot::inventory() {
	if (inventory_ == nullptr) {
		throw std::logic_error("Robot has no inventory");
	}
	return *inventory_;
}

const Inventory& Robot::inventory() const {
	if (inventory_ == nullptr) {
		throw std::logic_error("Robot has no inventory");
	}
	return *inventory_;
}
