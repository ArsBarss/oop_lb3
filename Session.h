#pragma once
#include "Level.h"
#include "Command.h"
#include "Rules.h"

class Session {
public:
	virtual ~Session() = default;
	virtual const Level& level() const = 0;
	virtual int number() const = 0;
	virtual const Rules& rules() const = 0;
	virtual bool abilityUsed() const = 0;
	virtual bool finished() const = 0;
	virtual std::vector<AbilityOption> options() const = 0;
	virtual bool execute(const Command& command) = 0;
	virtual std::vector<Event> drain() = 0;
};
