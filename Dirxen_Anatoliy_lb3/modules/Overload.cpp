#include "Overload.h"

std::string Overload::getName() const
{
	return kName;
}

std::string Overload::getDescription() const
{
	return "Перегрузка";
}

void Overload::merge(const Status&)
{
	// Несколько перегрузок работают как одна, поэтому объединять нечего.
}

bool Overload::tryBlockAbility()
{
	if (isUsed_)
	{
		return false;
	}
	isUsed_ = true;
	return true;
}

bool Overload::isFinished() const
{
	return isUsed_;
}
