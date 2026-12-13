#pragma once

#include <string>

#include "StatusKind.h"

class Robot;

class Status {
public:
	virtual ~Status() = default;

	virtual StatusKind kind() const = 0;
	virtual std::string name() const = 0;
	virtual int magnitude() const = 0;
	virtual void stack(int other_magnitude) = 0;
	virtual bool isExpired() const = 0;

	virtual bool blocksMovement() const = 0;
	virtual bool blocksAbilities() const = 0;
	virtual int attackBonus() const = 0;

	virtual void onAbilityBlocked() = 0;
	virtual int absorbDamage(int damage) = 0;
	virtual int onTurnEnd() = 0;
	virtual std::string onApply(Robot& robot) = 0;
};
