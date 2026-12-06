#include "Shield.h"

#include <algorithm>
#include <stdexcept>

Shield::Shield(int absorbCapacity)
	: remainingCapacity_(absorbCapacity)
{
	if (absorbCapacity <= 0)
	{
		throw std::invalid_argument("Shield capacity must be positive");
	}
}

std::string Shield::getName() const
{
	return kName;
}

std::string Shield::getDescription() const
{
	return "Щит (поглощает: " + std::to_string(remainingCapacity_) + ")";
}

void Shield::merge(const Status& other)
{
	// Тип уже проверен в StatusSet::add, поэтому приведение безопасно.
	remainingCapacity_ += static_cast<const Shield&>(other).remainingCapacity_;
}

int Shield::absorbDamage(int damage)
{
	const int absorbedDamage = std::min(damage, remainingCapacity_);
	remainingCapacity_ -= absorbedDamage;
	return damage - absorbedDamage;
}

bool Shield::isFinished() const
{
	return remainingCapacity_ <= 0;
}

std::vector<int> Shield::getState() const
{
	return {remainingCapacity_};
}

void Shield::setState(const std::vector<int>& state)
{
	if (state.size() != 1 || state[0] <= 0)
	{
		throw std::invalid_argument("Invalid shield state");
	}
	remainingCapacity_ = state[0];
}
