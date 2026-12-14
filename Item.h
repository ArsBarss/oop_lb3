#pragma once

#include <string>

#include "InteractionResult.h"
#include "ItemKind.h"

class Robot;

class Item {
public:
	virtual ~Item() = default;

	virtual ItemKind kind() const = 0;
	virtual std::string name() const = 0;
	virtual std::string description() const = 0;
	virtual InteractionResult use(Robot& user) = 0;
};
