#include "Inventory.h"

#include <stdexcept>

void Inventory::addItem(std::unique_ptr<Item> item)
{
	if (item == nullptr)
	{
		throw std::invalid_argument("Item cannot be null");
	}
	items_.push_back(std::move(item));
}

std::size_t Inventory::getItemCount() const
{
	return items_.size();
}

const Item& Inventory::getItem(std::size_t index) const
{
	if (index >= items_.size())
	{
		throw std::out_of_range("Item index out of range");
	}
	return *items_[index];
}

std::unique_ptr<Item> Inventory::takeItem(std::size_t index)
{
	if (index >= items_.size())
	{
		throw std::out_of_range("Item index out of range");
	}
	std::unique_ptr<Item> item = std::move(items_[index]);
	items_.erase(items_.begin() + static_cast<std::ptrdiff_t>(index));
	return item;
}
