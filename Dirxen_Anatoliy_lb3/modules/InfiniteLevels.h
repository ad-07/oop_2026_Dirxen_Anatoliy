#pragma once

#include <string>

#include "LevelBlueprint.h"
#include "Random.h"
#include "RandomLevelGenerator.h"

// Источник уровней для Game: бесконечный режим. Уровни создаются случайно, каждый следующий сложнее,
// игра продолжается до поражения игрока.
class InfiniteLevels
{
public:
	LevelBlueprint getBlueprint(int levelNumber, Random& random) const;
	bool isLast(int levelNumber) const;
	bool isValidLevel(int levelNumber) const;
	std::string getModeName() const;

private:
	RandomLevelGenerator generator_;
};
