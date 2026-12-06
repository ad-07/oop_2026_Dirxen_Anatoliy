#include "AbilityFactory.h"

#include <stdexcept>
#include <type_traits>

#include "AttackAround.h"
#include "EnemyAbility.h"
#include "Heal.h"
#include "RangedAttack.h"
#include "Teleport.h"

template <typename AbilityType>
void AbilityFactory::registerAbility()
{
	if constexpr (std::is_base_of_v<EnemyAbility, AbilityType>)
	{
		enemyIndices_.push_back(creators_.size());
	}
	names_.push_back(AbilityType::kName);
	creators_.push_back([]() { return std::make_unique<AbilityType>(); });
}

AbilityFactory::AbilityFactory(Random& random)
	: random_(random)
{
	registerAbility<AttackAround>();
	registerAbility<RangedAttack>();
	registerAbility<Heal>();
	registerAbility<Teleport>();
}

std::size_t AbilityFactory::getCount() const
{
	return creators_.size();
}

std::string AbilityFactory::getName(std::size_t index) const
{
	return names_.at(index);
}

std::unique_ptr<Ability> AbilityFactory::create(std::size_t index) const
{
	return creators_.at(index)();
}

std::unique_ptr<Ability> AbilityFactory::createByName(const std::string& name) const
{
	for (std::size_t index = 0; index < names_.size(); ++index)
	{
		if (names_[index] == name)
		{
			return create(index);
		}
	}
	throw std::invalid_argument("Unknown ability: " + name);
}

std::unique_ptr<Ability> AbilityFactory::createRandomEnemyAbility() const
{
	return create(enemyIndices_[random_.nextIndex(enemyIndices_.size())]);
}
