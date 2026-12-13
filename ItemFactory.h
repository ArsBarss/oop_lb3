#pragma once

#include <memory>

#include "Item.h"
#include "ItemKind.h"
#include "RandomGenerator.h"

class ItemFactory {
public:
	std::unique_ptr<Item> create(ItemKind kind) const;
	ItemKind randomKind(RandomGenerator& random) const;
};
