#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "AbilityFactory.h"
#include "EnemyController.h"
#include "Factory.h"
#include "Field.h"
#include "Random.h"
#include "Robot.h"

// Один уровень игры: поле, вражеские роботы и фабрики. Робот игрока уровню не принадлежит,
// потому что переходит с уровня на уровень.
class Level
{
public:
	Level(int width, int height, Random& random);

	Field& getField();
	const Field& getField() const;

	void addEnemy(std::unique_ptr<Robot> enemy);
	// Фабрика занимает свои клетки: они должны быть свободны.
	void addFactory(const Factory& factory);
	void placePlayer(Robot& player);

	void takeEnemiesTurn(const EnemyController& controller, Robot& player);
	// Фабрики, у которых подошло время, выпускают врагов рядом с собой.
	void runFactories(const AbilityFactory& abilityFactory, int strengthPercent);
	void endEnemiesTurn();
	void removeDestroyedEnemies();

	std::size_t getEnemyCount() const;
	Robot& getEnemy(std::size_t index);
	const Robot& getEnemy(std::size_t index) const;
	std::size_t getFactoryCount() const;
	const Factory& getFactory(std::size_t index) const;

private:
	Field field_;
	std::vector<std::unique_ptr<Robot>> enemies_;
	std::vector<Factory> factories_;
};
