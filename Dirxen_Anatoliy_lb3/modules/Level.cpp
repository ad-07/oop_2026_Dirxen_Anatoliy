#include "Level.h"

#include <algorithm>
#include <stdexcept>

Level::Level(int width, int height, Random& random)
	: field_(width, height, random)
{
}

Field& Level::getField()
{
	return field_;
}

const Field& Level::getField() const
{
	return field_;
}

void Level::addEnemy(std::unique_ptr<Robot> enemy)
{
	if (enemy == nullptr || !enemy->isEnemy())
	{
		throw std::invalid_argument("Only enemy robots can be added as enemies");
	}
	field_.addRobot(*enemy);
	enemies_.push_back(std::move(enemy));
}

void Level::addFactory(const Factory& factory)
{
	const std::vector<std::pair<int, int>> cells = factory.occupiedCells();
	for (const std::pair<int, int>& cell : cells)
	{
		if (!field_.isFree(cell.first, cell.second))
		{
			throw std::invalid_argument("Factory must be placed on free cells");
		}
	}
	for (const std::pair<int, int>& cell : cells)
	{
		field_.setCellType(cell.first, cell.second, Cell::Type::kFactory);
	}
	factories_.push_back(factory);
}

void Level::placePlayer(Robot& player)
{
	field_.addRobot(player);
}

void Level::takeEnemiesTurn(const EnemyController& controller, Robot& player)
{
	for (const std::unique_ptr<Robot>& enemy : enemies_)
	{
		controller.takeTurn(*enemy, player, field_);
	}
}

void Level::runFactories(const AbilityFactory& abilityFactory, int strengthPercent)
{
	for (Factory& factory : factories_)
	{
		if (!factory.advanceTurn())
		{
			continue;
		}
		const std::optional<std::pair<int, int>> exit = factory.findExit(field_);
		if (exit.has_value())
		{
			std::unique_ptr<Robot> robot(factory.produceRobot(exit->first, exit->second, strengthPercent));
			robot->addAbility(abilityFactory.createRandomEnemyAbility());
			addEnemy(std::move(robot));
		}
	}
}

void Level::endEnemiesTurn()
{
	for (const std::unique_ptr<Robot>& enemy : enemies_)
	{
		enemy->endTurn();
	}
}

void Level::removeDestroyedEnemies()
{
	for (const std::unique_ptr<Robot>& enemy : enemies_)
	{
		if (!enemy->isAlive())
		{
			field_.removeRobot(*enemy);
		}
	}
	enemies_.erase(std::remove_if(enemies_.begin(), enemies_.end(),
		[](const std::unique_ptr<Robot>& enemy) { return !enemy->isAlive(); }), enemies_.end());
}

std::size_t Level::getEnemyCount() const
{
	return enemies_.size();
}

Robot& Level::getEnemy(std::size_t index)
{
	return *enemies_.at(index);
}

const Robot& Level::getEnemy(std::size_t index) const
{
	return *enemies_.at(index);
}

std::size_t Level::getFactoryCount() const
{
	return factories_.size();
}

const Factory& Level::getFactory(std::size_t index) const
{
	return factories_.at(index);
}
