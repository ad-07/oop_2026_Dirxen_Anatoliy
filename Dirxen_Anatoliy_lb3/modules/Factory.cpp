#include "Factory.h"

#include <stdexcept>

#include "Field.h"
#include "Robot.h"

namespace
{
	constexpr int kRobotHealth = 30;
	constexpr int kRobotAttack = 6;
	constexpr int kRobotPower = 15;
	constexpr int kRobotXpNextLevel = 50;
	constexpr int kRobotSpeed = 2;
	constexpr int kRobotVision = 4;
	constexpr int kPercentTotal = 100;
}

Factory::Factory(int x, int y, int productionPeriod)
	: x_(x), y_(y), productionPeriod_(productionPeriod), turnsLeft_(productionPeriod)
{
	if (x < 0 || y < 0 || productionPeriod <= 0)
	{
		throw std::invalid_argument("Invalid factory parameters");
	}
}

int Factory::getX() const
{
	return x_;
}

int Factory::getY() const
{
	return y_;
}

int Factory::getProductionPeriod() const
{
	return productionPeriod_;
}

int Factory::getTurnsLeft() const
{
	return turnsLeft_;
}

void Factory::restoreTurnsLeft(int turnsLeft)
{
	if (turnsLeft < 0 || turnsLeft > productionPeriod_)
	{
		throw std::invalid_argument("Invalid factory timer");
	}
	turnsLeft_ = turnsLeft;
}

std::vector<std::pair<int, int>> Factory::occupiedCells() const
{
	std::vector<std::pair<int, int>> cells;
	for (int cellY = y_; cellY < y_ + kSize; ++cellY)
	{
		for (int cellX = x_; cellX < x_ + kSize; ++cellX)
		{
			cells.emplace_back(cellX, cellY);
		}
	}
	return cells;
}

bool Factory::occupies(int cellX, int cellY) const
{
	return cellX >= x_ && cellX < x_ + kSize && cellY >= y_ && cellY < y_ + kSize;
}

bool Factory::advanceTurn()
{
	if (turnsLeft_ > 0)
	{
		--turnsLeft_;
	}
	return turnsLeft_ == 0;
}

std::optional<std::pair<int, int>> Factory::findExit(const Field& field) const
{
	for (int cellY = y_ - 1; cellY <= y_ + kSize; ++cellY)
	{
		for (int cellX = x_ - 1; cellX <= x_ + kSize; ++cellX)
		{
			if (!occupies(cellX, cellY) && field.isFree(cellX, cellY))
			{
				return std::make_pair(cellX, cellY);
			}
		}
	}
	return std::nullopt;
}

Robot* Factory::produceRobot(int robotX, int robotY, int strengthPercent)
{
	if (turnsLeft_ != 0)
	{
		throw std::logic_error("Factory is not ready to produce a robot");
	}
	turnsLeft_ = productionPeriod_;
	if (strengthPercent <= 0)
	{
		throw std::invalid_argument("Robot strength must be positive");
	}
	return new Robot(kRobotHealth * strengthPercent / kPercentTotal, kRobotAttack * strengthPercent / kPercentTotal,
		kRobotPower, kRobotXpNextLevel,
		kRobotSpeed, kRobotVision, true, robotX, robotY);
}
