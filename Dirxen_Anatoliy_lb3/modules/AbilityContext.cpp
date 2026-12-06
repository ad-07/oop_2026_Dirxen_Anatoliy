#include "AbilityContext.h"

#include <stdexcept>

AbilityContext::AbilityContext(Robot& user, Field& field, std::optional<std::pair<int, int>> target)
	: user_(user), field_(field), target_(target)
{
}

Robot& AbilityContext::getUser() const
{
	return user_;
}

Field& AbilityContext::getField() const
{
	return field_;
}

bool AbilityContext::hasTarget() const
{
	return target_.has_value();
}

int AbilityContext::getTargetX() const
{
	if (!target_.has_value())
	{
		throw std::logic_error("Ability context has no target");
	}
	return target_->first;
}

int AbilityContext::getTargetY() const
{
	if (!target_.has_value())
	{
		throw std::logic_error("Ability context has no target");
	}
	return target_->second;
}
