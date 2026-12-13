#include "ItemPickupStatus.h"

#include "ItemFactory.h"
#include "Robot.h"

std::string ItemPickupStatus::onApply(Robot& robot) {
	if (!robot.hasInventory()) {
		return "";
	}
	std::unique_ptr<Item> item = ItemFactory().create(item_kind_);
	const std::string message = robot.name() + " picked up " + item->name() + ".";
	robot.inventory().add(std::move(item));
	return message;
}
