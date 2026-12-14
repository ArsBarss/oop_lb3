#include "StatusCollection.h"

#include <cstddef>

void StatusCollection::add(std::unique_ptr<Status> status) {
	if (status == nullptr || status->isExpired()) {
		return;
	}
	for (const std::unique_ptr<Status>& existing : statuses_) {
		if (existing->kind() == status->kind()) {
			existing->stack(status->magnitude());
			return;
		}
	}
	statuses_.push_back(std::move(status));
}

bool StatusCollection::blocksMovement() const {
	for (const std::unique_ptr<Status>& status : statuses_) {
		if (status->blocksMovement()) {
			return true;
		}
	}
	return false;
}

bool StatusCollection::blocksAbilities() const {
	for (const std::unique_ptr<Status>& status : statuses_) {
		if (status->blocksAbilities()) {
			return true;
		}
	}
	return false;
}

int StatusCollection::attackBonus() const {
	int bonus = 0;
	for (const std::unique_ptr<Status>& status : statuses_) {
		bonus += status->attackBonus();
	}
	return bonus;
}

void StatusCollection::notifyAbilityBlocked() {
	for (const std::unique_ptr<Status>& status : statuses_) {
		if (status->blocksAbilities()) {
			status->onAbilityBlocked();
		}
	}
	removeExpired();
}

int StatusCollection::absorbDamage(int damage) {
	for (const std::unique_ptr<Status>& status : statuses_) {
		damage = status->absorbDamage(damage);
	}
	removeExpired();
	return damage;
}

int StatusCollection::endTurn() {
	int damage = 0;
	for (const std::unique_ptr<Status>& status : statuses_) {
		damage += status->onTurnEnd();
	}
	removeExpired();
	return damage;
}

void StatusCollection::removeExpired() {
	std::size_t i = 0;
	while (i < statuses_.size()) {
		if (statuses_[i]->isExpired()) {
			statuses_.erase(statuses_.begin() + i);
		} else {
			++i;
		}
	}
}

std::string StatusCollection::describe() const {
	if (statuses_.empty()) {
		return "none";
	}
	std::string text;
	for (std::size_t i = 0; i < statuses_.size(); ++i) {
		if (i > 0) {
			text += ", ";
		}
		text += statuses_[i]->name() + "(" +
				std::to_string(statuses_[i]->magnitude()) + ")";
	}
	return text;
}
