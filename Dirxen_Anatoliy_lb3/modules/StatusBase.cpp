#include "StatusBase.h"

#include <stdexcept>

void StatusBase::onApply(Robot&)
{
}

int StatusBase::advanceTurn()
{
	return 0;
}

bool StatusBase::blocksMovement() const
{
	return false;
}

bool StatusBase::tryBlockAbility()
{
	return false;
}

int StatusBase::absorbDamage(int damage)
{
	return damage;
}

int StatusBase::modifyAttack(int attack) const
{
	return attack;
}

std::vector<int> StatusBase::getState() const
{
	return {};
}

void StatusBase::setState(const std::vector<int>& state)
{
	if (!state.empty())
	{
		throw std::invalid_argument("This status has no state");
	}
}
