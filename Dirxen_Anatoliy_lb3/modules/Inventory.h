#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "Item.h"

class Inventory
{
public:
	void addItem(std::unique_ptr<Item> item);
	std::size_t getItemCount() const;
	const Item& getItem(std::size_t index) const;
	// Забирает предмет из инвентаря, чтобы использовать его.
	std::unique_ptr<Item> takeItem(std::size_t index);

private:
	std::vector<std::unique_ptr<Item>> items_;
};
