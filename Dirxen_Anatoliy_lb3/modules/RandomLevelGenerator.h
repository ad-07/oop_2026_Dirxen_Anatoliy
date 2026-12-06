#pragma once

#include <utility>
#include <vector>

#include "Cell.h"
#include "LevelBlueprint.h"
#include "Random.h"

// Случайно описывает уровень. Чем больше номер уровня, тем больше поле, враги сильнее и многочисленнее,
// а клеток со статусами больше. Все свободные клетки достижимы из точки старта игрока.
class RandomLevelGenerator
{
public:
	LevelBlueprint generate(int levelNumber, Random& random) const;

private:
	using Cells = std::vector<Cell::Type>;

	void placeTerrain(LevelBlueprint& blueprint, int levelNumber, Random& random) const;
	void placeFactory(LevelBlueprint& blueprint, Random& random) const;
	// Клетки, до которых можно дойти от старта, не проходя через фабрики.
	std::vector<bool> findReachable(const LevelBlueprint& blueprint) const;
	void wallOffUnreachable(LevelBlueprint& blueprint) const;
	void placeEnemies(LevelBlueprint& blueprint, int levelNumber, Random& random) const;
	bool isCellFree(const LevelBlueprint& blueprint, int x, int y) const;
	int indexOf(const LevelBlueprint& blueprint, int x, int y) const;
};
