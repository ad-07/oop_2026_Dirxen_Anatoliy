#include "Choice.h"

#include <stdexcept>

Choice::Choice(const std::string& title, bool canCancel)
	: title_(title), canCancel_(canCancel)
{
}

void Choice::add(const std::string& label, const std::function<std::string()>& action)
{
	if (!action)
	{
		throw std::invalid_argument("Choice action cannot be empty");
	}
	labels_.push_back(label);
	actions_.push_back(action);
}

const std::string& Choice::getTitle() const
{
	return title_;
}

const std::vector<std::string>& Choice::getLabels() const
{
	return labels_;
}

bool Choice::canCancel() const
{
	return canCancel_;
}

bool Choice::isEmpty() const
{
	return labels_.empty();
}

std::string Choice::choose(std::size_t index) const
{
	if (index >= actions_.size())
	{
		throw std::out_of_range("Choice index out of range");
	}
	return actions_[index]();
}
