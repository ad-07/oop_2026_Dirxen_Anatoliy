#include "Cell.h"

#include <stdexcept>

namespace
{
	constexpr int kFloorMoveCost = 1;
	constexpr int kSwampMoveCost = 2;
}

Cell::Cell(Type type)
	: type_(type), robot_(nullptr), discovered_(false)
{
}

Cell::Type Cell::getType() const
{
	return type_;
}

void Cell::setType(Type newType)
{
	if (robot_ != nullptr)
	{
		throw std::logic_error("Cannot change the type of an occupied cell");
	}
	type_ = newType;
	if (!isWalkable())
	{
		statusNames_.clear();
	}
}

bool Cell::isWalkable() const
{
	return type_ == Type::kFloor || type_ == Type::kSwamp;
}

int Cell::getMoveCost() const
{
	return type_ == Type::kSwamp ? kSwampMoveCost : kFloorMoveCost;
}

Robot* Cell::getRobot() const
{
	return robot_;
}

void Cell::setRobot(Robot* newRobot)
{
	if (newRobot != nullptr && !isWalkable())
	{
		throw std::logic_error("Robot cannot stand on an unwalkable cell");
	}
	robot_ = newRobot;
}

bool Cell::isDiscovered() const
{
	return discovered_;
}

void Cell::discover()
{
	discovered_ = true;
}

const std::vector<std::string>& Cell::getStatusNames() const
{
	return statusNames_;
}

bool Cell::hasStatuses() const
{
	return !statusNames_.empty();
}

void Cell::addStatusName(const std::string& name)
{
	if (!isWalkable())
	{
		throw std::logic_error("Only walkable cells can apply statuses");
	}
	if (statusNames_.size() >= kMaxStatusCount)
	{
		throw std::logic_error("Cell cannot apply more than two statuses");
	}
	statusNames_.push_back(name);
}

void Cell::removeStatusNameAt(std::size_t index)
{
	if (index >= statusNames_.size())
	{
		throw std::out_of_range("Status index out of range");
	}
	statusNames_.erase(statusNames_.begin() + static_cast<std::ptrdiff_t>(index));
}
