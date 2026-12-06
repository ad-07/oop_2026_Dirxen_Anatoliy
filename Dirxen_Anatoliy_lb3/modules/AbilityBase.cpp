#include "AbilityBase.h"

#include <stdexcept>

bool AbilityBase::canUpgrade() const
{
	return upgradeCount_ < kMaxUpgradeCount;
}

void AbilityBase::upgrade()
{
	if (!canUpgrade())
	{
		throw std::logic_error("Ability cannot be upgraded anymore");
	}
	++upgradeCount_;
	applyUpgrade();
}

int AbilityBase::getUpgradeCount() const
{
	return upgradeCount_;
}

std::string AbilityBase::getDescription() const
{
	return getName() + " (энергия: " + std::to_string(getCost()) + ")";
}
