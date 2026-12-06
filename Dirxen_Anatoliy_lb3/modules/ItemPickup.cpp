#include "ItemPickup.h"

#include <stdexcept>

#include "Inventory.h"
#include "Robot.h"

ItemPickup::ItemPickup(std::unique_ptr<Item> item)
	: item_(std::move(item))
{
	if (item_ == nullptr)
	{
		throw std::invalid_argument("Item cannot be null");
	}
}

std::string ItemPickup::getName() const
{
	return kName;
}

std::string ItemPickup::getDescription() const
{
	return "Находка предмета";
}

void ItemPickup::merge(const Status&)
{
	// Статус срабатывает сразу при наложении и не хранится, объединять нечего.
}

void ItemPickup::onApply(Robot& target)
{
	isApplied_ = true;
	Inventory* inventory = target.getInventory();
	if (inventory == nullptr)
	{
		return;
	}
	target.recordEvent("Найден предмет: " + item_->getName());
	inventory->addItem(std::move(item_));
}

bool ItemPickup::isFinished() const
{
	return isApplied_;
}
