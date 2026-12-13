#include "Inventory.h"

#include <utility>

void Inventory::add(std::unique_ptr<Item> item) {
	if (item != nullptr) {
		items_.push_back(std::move(item));
	}
}

const Item& Inventory::at(std::size_t index) const {
	return *items_.at(index);
}

std::unique_ptr<Item> Inventory::take(std::size_t index) {
	std::unique_ptr<Item> item = std::move(items_.at(index));
	items_.erase(items_.begin() + index);
	return item;
}
