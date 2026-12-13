#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Status.h"

class StatusCollection {
public:
	void add(std::unique_ptr<Status> status);

	bool blocksMovement() const;
	bool blocksAbilities() const;
	int attackBonus() const;

	void notifyAbilityBlocked();
	int absorbDamage(int damage);
	int endTurn();

	std::string describe() const;

private:
	friend class SnapshotCodec;

	void removeExpired();

	std::vector<std::unique_ptr<Status>> statuses_;
};
