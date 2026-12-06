#include "Field.h"

#include <stdexcept>

#include "Robot.h"

namespace
{
	// Чем больше статусов на клетке, тем реже такие клетки встречаются.
	constexpr int kPercentTotal = 100;
}

Field::Field(int width, int height, Random& random)
	: width_(width), height_(height), random_(random), statusFactory_(random)
{
	if (width < kMinSize || height < kMinSize || width > kMaxSize || height > kMaxSize)
	{
		throw std::invalid_argument("Invalid field size");
	}
	cells_.assign(static_cast<size_t>(width * height), Cell(Cell::Type::kFloor));
	generateTerrain();
}

int Field::getWidth() const
{
	return width_;
}

int Field::getHeight() const
{
	return height_;
}

bool Field::isInside(int x, int y) const
{
	return x >= 0 && y >= 0 && x < width_ && y < height_;
}

bool Field::isWalkable(int x, int y) const
{
	return isInside(x, y) && getCell(x, y).isWalkable();
}

bool Field::isFree(int x, int y) const
{
	return isWalkable(x, y) && getCell(x, y).getRobot() == nullptr;
}

const Cell& Field::getCell(int x, int y) const
{
	return cells_[static_cast<size_t>(indexOf(x, y))];
}

Robot* Field::getRobot(int x, int y) const
{
	return isInside(x, y) ? getCell(x, y).getRobot() : nullptr;
}

std::vector<Robot*> Field::getRobotsInRadius(int centerX, int centerY, int radius) const
{
	std::vector<Robot*> robots;
	for (int y = centerY - radius; y <= centerY + radius; ++y)
	{
		for (int x = centerX - radius; x <= centerX + radius; ++x)
		{
			Robot* robot = getRobot(x, y);
			if (robot != nullptr)
			{
				robots.push_back(robot);
			}
		}
	}
	return robots;
}

void Field::setCellType(int x, int y, Cell::Type type)
{
	cellAt(x, y).setType(type);
}

void Field::addRobot(Robot& robot)
{
	if (!isFree(robot.getX(), robot.getY()))
	{
		throw std::invalid_argument("Robot cannot be placed on this cell");
	}
	cellAt(robot.getX(), robot.getY()).setRobot(&robot);
}

void Field::removeRobot(const Robot& robot)
{
	Cell& cell = cellAt(robot.getX(), robot.getY());
	if (cell.getRobot() == &robot)
	{
		cell.setRobot(nullptr);
	}
}

bool Field::moveRobot(Robot& robot, int newX, int newY)
{
	if (!isFree(newX, newY) || getRobot(robot.getX(), robot.getY()) != &robot)
	{
		return false;
	}
	cellAt(robot.getX(), robot.getY()).setRobot(nullptr);
	cellAt(newX, newY).setRobot(&robot);
	return true;
}

void Field::discoverCell(int x, int y)
{
	cellAt(x, y).discover();
}

void Field::revealAround(const Robot& observer)
{
	for (int y = 0; y < height_; ++y)
	{
		for (int x = 0; x < width_; ++x)
		{
			Cell& cell = cellAt(x, y);
			if (observer.canSee(x, y) && cell.getType() != Cell::Type::kFloor)
			{
				cell.discover();
			}
		}
	}
}

void Field::addCellStatus(int x, int y, const std::string& statusName)
{
	cellAt(x, y).addStatusName(statusName);
}

void Field::generateCellStatuses(int noStatusPercent, int oneStatusPercent)
{
	if (noStatusPercent < 0 || oneStatusPercent < 0 || noStatusPercent + oneStatusPercent > kPercentTotal)
	{
		throw std::invalid_argument("Invalid status probabilities");
	}
	for (int y = 0; y < height_; ++y)
	{
		for (int x = 0; x < width_; ++x)
		{
			if (!isWalkable(x, y))
			{
				continue;
			}
			const int statusCount = rollCellStatusCount(noStatusPercent, oneStatusPercent);
			for (int index = 0; index < statusCount; ++index)
			{
				addCellStatus(x, y, statusFactory_.chooseRandomCellStatusName());
			}
		}
	}
}

void Field::applyCellStatuses(Robot& robot)
{
	Cell& cell = cellAt(robot.getX(), robot.getY());
	const std::vector<std::string> statusNames = cell.getStatusNames();
	if (statusNames.empty())
	{
		return;
	}
	for (const std::string& name : statusNames)
	{
		robot.addStatus(statusFactory_.createCellStatus(name));
	}
	cell.removeStatusNameAt(random_.nextIndex(statusNames.size()));
}

void Field::generateTerrain()
{
	for (int y = 0; y < height_; ++y)
	{
		for (int x = 0; x < width_; ++x)
		{
			const bool isBorder = x == 0 || y == 0 || x == width_ - 1 || y == height_ - 1;
			const bool isMiddleWall = x == width_ / 2 && y >= 2 && y < height_ - 2;
			const bool isSwamp = x >= 2 && x <= width_ / 2 - 2 && y >= height_ / 2 && y <= height_ / 2 + 1;

			if (isBorder || isMiddleWall)
			{
				cellAt(x, y).setType(Cell::Type::kWall);
			}
			else if (isSwamp)
			{
				cellAt(x, y).setType(Cell::Type::kSwamp);
			}
		}
	}
}

int Field::rollCellStatusCount(int noStatusPercent, int oneStatusPercent)
{
	const int roll = random_.nextInt(1, kPercentTotal);
	if (roll <= noStatusPercent)
	{
		return 0;
	}
	return roll <= noStatusPercent + oneStatusPercent ? 1 : 2;
}

Cell& Field::cellAt(int x, int y)
{
	return cells_[static_cast<size_t>(indexOf(x, y))];
}

int Field::indexOf(int x, int y) const
{
	if (!isInside(x, y))
	{
		throw std::out_of_range("Cell coordinates out of range");
	}
	return y * width_ + x;
}
