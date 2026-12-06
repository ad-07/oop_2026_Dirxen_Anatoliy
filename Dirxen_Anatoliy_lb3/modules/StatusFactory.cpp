#include "StatusFactory.h"

#include <stdexcept>

#include "AttackBoost.h"
#include "AttackBooster.h"
#include "Burning.h"
#include "EnergyCell.h"
#include "HealthPotion.h"
#include "ItemPickup.h"
#include "Overload.h"
#include "Shield.h"
#include "Slow.h"

namespace
{
	constexpr int kSlowTurnCount = 1;
	constexpr int kBurningTurnCount = 3;
	constexpr int kBurningDamage = 3;
	constexpr int kShieldCapacity = 10;
	constexpr int kBoostTurnCount = 3;
	constexpr int kBoostBonus = 5;
}

StatusFactory::StatusFactory(Random& random)
	: random_(random)
{
	itemCreators_.push_back([]() { return std::make_unique<HealthPotion>(); });
	itemCreators_.push_back([]() { return std::make_unique<EnergyCell>(); });
	itemCreators_.push_back([]() { return std::make_unique<AttackBooster>(); });

	statusNames_ = {Slow::kName, Overload::kName, Burning::kName, Shield::kName, ItemPickup::kName,
		AttackBoost::kName};
	statusCreators_.push_back([]() { return std::make_unique<Slow>(kSlowTurnCount); });
	statusCreators_.push_back([]() { return std::make_unique<Overload>(); });
	statusCreators_.push_back([]() { return std::make_unique<Burning>(kBurningTurnCount, kBurningDamage); });
	statusCreators_.push_back([]() { return std::make_unique<Shield>(kShieldCapacity); });
	statusCreators_.push_back([this]() { return std::make_unique<ItemPickup>(createRandomItem()); });
	statusCreators_.push_back([]() { return std::make_unique<AttackBoost>(kBoostTurnCount, kBoostBonus); });
	// Усиление атаки клетки не накладывают: оно появляется только от предмета.
	cellStatusIndices_ = {0, 1, 2, 3, 4};
}

std::string StatusFactory::chooseRandomCellStatusName()
{
	return statusNames_[cellStatusIndices_[random_.nextIndex(cellStatusIndices_.size())]];
}

std::unique_ptr<Status> StatusFactory::createCellStatus(const std::string& name)
{
	for (std::size_t index : cellStatusIndices_)
	{
		if (statusNames_[index] == name)
		{
			return statusCreators_[index]();
		}
	}
	throw std::invalid_argument("This status cannot be applied by a cell: " + name);
}

std::unique_ptr<Status> StatusFactory::createStatus(const std::string& name)
{
	for (std::size_t index = 0; index < statusNames_.size(); ++index)
	{
		if (statusNames_[index] == name)
		{
			return statusCreators_[index]();
		}
	}
	throw std::invalid_argument("Unknown status: " + name);
}

std::unique_ptr<Item> StatusFactory::createItem(const std::string& name)
{
	for (const std::function<std::unique_ptr<Item>()>& creator : itemCreators_)
	{
		std::unique_ptr<Item> item = creator();
		if (item->getName() == name)
		{
			return item;
		}
	}
	throw std::invalid_argument("Unknown item: " + name);
}

std::unique_ptr<Item> StatusFactory::createRandomItem()
{
	return itemCreators_[random_.nextIndex(itemCreators_.size())]();
}
