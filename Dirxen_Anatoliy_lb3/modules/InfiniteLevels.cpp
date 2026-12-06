#include "InfiniteLevels.h"

LevelBlueprint InfiniteLevels::getBlueprint(int levelNumber, Random& random) const
{
	return generator_.generate(levelNumber, random);
}

bool InfiniteLevels::isLast(int) const
{
	return false;
}

bool InfiniteLevels::isValidLevel(int levelNumber) const
{
	return levelNumber >= 1;
}

std::string InfiniteLevels::getModeName() const
{
	return "infinite";
}
