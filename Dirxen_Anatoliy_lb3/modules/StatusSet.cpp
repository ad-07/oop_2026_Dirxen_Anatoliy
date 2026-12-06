#include "StatusSet.h"

#include <algorithm>
#include <stdexcept>
#include <typeinfo>

bool StatusSet::add(std::unique_ptr<Status> status, Robot& owner)
{
	if (status == nullptr)
	{
		throw std::invalid_argument("Status cannot be null");
	}
	status->onApply(owner);
	if (status->isFinished())
	{
		return false;
	}
	for (const std::unique_ptr<Status>& existing : statuses_)
	{
		if (typeid(*existing) == typeid(*status))
		{
			existing->merge(*status);
			return true;
		}
	}
	statuses_.push_back(std::move(status));
	return true;
}

int StatusSet::advanceTurn()
{
	int periodicDamage = 0;
	for (const std::unique_ptr<Status>& status : statuses_)
	{
		periodicDamage += status->advanceTurn();
	}
	removeFinished();
	return periodicDamage;
}

bool StatusSet::isMovementBlocked() const
{
	return std::any_of(statuses_.begin(), statuses_.end(),
		[](const std::unique_ptr<Status>& status) { return status->blocksMovement(); });
}

bool StatusSet::tryBlockAbility()
{
	bool isBlocked = false;
	for (const std::unique_ptr<Status>& status : statuses_)
	{
		if (status->tryBlockAbility())
		{
			isBlocked = true;
			break;
		}
	}
	removeFinished();
	return isBlocked;
}

int StatusSet::absorbDamage(int damage)
{
	int remainingDamage = damage;
	for (const std::unique_ptr<Status>& status : statuses_)
	{
		remainingDamage = status->absorbDamage(remainingDamage);
	}
	removeFinished();
	return remainingDamage;
}

int StatusSet::modifyAttack(int attack) const
{
	int modifiedAttack = attack;
	for (const std::unique_ptr<Status>& status : statuses_)
	{
		modifiedAttack = status->modifyAttack(modifiedAttack);
	}
	return modifiedAttack;
}

void StatusSet::clear()
{
	statuses_.clear();
}

std::size_t StatusSet::getCount() const
{
	return statuses_.size();
}

const Status& StatusSet::get(std::size_t index) const
{
	if (index >= statuses_.size())
	{
		throw std::out_of_range("Status index out of range");
	}
	return *statuses_[index];
}

void StatusSet::removeFinished()
{
	statuses_.erase(
		std::remove_if(statuses_.begin(), statuses_.end(),
			[](const std::unique_ptr<Status>& status) { return status->isFinished(); }),
		statuses_.end());
}
