#pragma once

#include <string>

#include "LevelBlueprint.h"
#include "Random.h"
#include "RandomLevelGenerator.h"

// Источник уровней для Game: ровно kLevelCount случайных уровней, каждый следующий сложнее.
template <int kLevelCount>
class RandomLevels
{
	static_assert(kLevelCount > 0, "There must be at least one level");

public:
	LevelBlueprint getBlueprint(int levelNumber, Random& random) const
	{
		return generator_.generate(levelNumber, random);
	}

	bool isLast(int levelNumber) const
	{
		return levelNumber >= kLevelCount;
	}

	bool isValidLevel(int levelNumber) const
	{
		return levelNumber >= 1 && levelNumber <= kLevelCount;
	}

	std::string getModeName() const
	{
		return "random" + std::to_string(kLevelCount);
	}

private:
	RandomLevelGenerator generator_;
};
