#pragma once

#include <utility>
#include <vector>

#include "Cell.h"
#include "Field.h"

// Описание уровня: рельеф, расположение игрока, врагов и фабрик. Не содержит игровых объектов.
// Одинаково описывает уровень из файла и случайно созданный; объекты по нему создаёт LevelBuilder.
struct LevelBlueprint
{
	struct EnemySpawn
	{
		int x;
		int y;
		// Ранг врага: уровень, до которого враг сразу прокачан.
		int rank;
	};

	int width = 0;
	int height = 0;
	// Тип каждой клетки, строка за строкой (width * height элементов).
	std::vector<Cell::Type> cells;
	std::pair<int, int> playerStart{1, 1};
	std::vector<EnemySpawn> enemies;
	// Левые верхние клетки фабрик размером 2x2.
	std::vector<std::pair<int, int>> factories;
	// Вероятности (в процентах) того, что у клетки будет 0 и 1 статус.
	int noStatusPercent = Field::kDefaultNoStatusPercent;
	int oneStatusPercent = Field::kDefaultOneStatusPercent;
};
