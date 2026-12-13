#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "Item.h"

class Inventory {
public:
	void add(std::unique_ptr<Item> item);

	std::size_t size() const { return items_.size(); }
	const Item& at(std::size_t index) const;

	std::unique_ptr<Item> take(std::size_t index);

private:
	std::vector<std::unique_ptr<Item>> items_;
};
