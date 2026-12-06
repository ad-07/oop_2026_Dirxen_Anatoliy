#include "RandomLevelGenerator.h"

#include <algorithm>
#include <cstdlib>
#include <queue>
#include <stdexcept>

namespace
{
	constexpr int kBaseWidth = 14;
	constexpr int kBaseHeight = 10;
	constexpr int kMaxWidth = 40;
	constexpr int kMaxHeight = 24;
	constexpr int kWidthGrowth = 2;

	constexpr int kPercentTotal = 100;
	constexpr int kBaseWallPercent = 8;
	constexpr int kMaxWallPercent = 20;
	constexpr int kSwampPercent = 10;

	constexpr int kBaseEnemyCount = 2;
	constexpr int kMaxEnemyCount = 12;
	// Враги не появляются ближе этого расстояния от игрока.
	constexpr int kMinEnemyDistance = 5;
	constexpr int kPlacementAttempts = 300;

	constexpr int kMinNoStatusPercent = 30;
	constexpr int kMaxOneStatusPercent = 40;
	constexpr int kNoStatusPercentDrop = 4;
	constexpr int kOneStatusPercentGrowth = 2;
}

LevelBlueprint RandomLevelGenerator::generate(int levelNumber, Random& random) const
{
	if (levelNumber < 1)
	{
		throw std::invalid_argument("Level number must be positive");
	}
	LevelBlueprint blueprint;
	blueprint.width = std::min(kMaxWidth, kBaseWidth + kWidthGrowth * (levelNumber - 1));
	blueprint.height = std::min(kMaxHeight, kBaseHeight + levelNumber - 1);
	blueprint.playerStart = {1, 1};
	blueprint.noStatusPercent = std::max(kMinNoStatusPercent,
		Field::kDefaultNoStatusPercent - kNoStatusPercentDrop * (levelNumber - 1));
	blueprint.oneStatusPercent = std::min(kMaxOneStatusPercent,
		Field::kDefaultOneStatusPercent + kOneStatusPercentGrowth * (levelNumber - 1));

	placeTerrain(blueprint, levelNumber, random);
	placeFactory(blueprint, random);
	wallOffUnreachable(blueprint);
	placeEnemies(blueprint, levelNumber, random);
	return blueprint;
}

void RandomLevelGenerator::placeTerrain(LevelBlueprint& blueprint, int levelNumber, Random& random) const
{
	const int wallPercent = std::min(kMaxWallPercent, kBaseWallPercent + levelNumber);
	blueprint.cells.assign(static_cast<std::size_t>(blueprint.width * blueprint.height), Cell::Type::kFloor);
	for (int y = 0; y < blueprint.height; ++y)
	{
		for (int x = 0; x < blueprint.width; ++x)
		{
			const bool isBorder = x == 0 || y == 0 || x == blueprint.width - 1 || y == blueprint.height - 1;
			const bool isStartArea = x <= 2 && y <= 2;
			const int roll = random.nextInt(1, kPercentTotal);
			Cell::Type type = Cell::Type::kFloor;
			if (isBorder || (!isStartArea && roll <= wallPercent))
			{
				type = Cell::Type::kWall;
			}
			else if (!isStartArea && roll > wallPercent && roll <= wallPercent + kSwampPercent)
			{
				type = Cell::Type::kSwamp;
			}
			blueprint.cells[static_cast<std::size_t>(indexOf(blueprint, x, y))] = type;
		}
	}
}

void RandomLevelGenerator::placeFactory(LevelBlueprint& blueprint, Random& random) const
{
	for (int attempt = 0; attempt < kPlacementAttempts; ++attempt)
	{
		const int x = random.nextInt(kMinEnemyDistance, blueprint.width - 3);
		const int y = random.nextInt(kMinEnemyDistance, blueprint.height - 3);
		bool isFree = true;
		for (int dy = 0; dy < 2; ++dy)
		{
			for (int dx = 0; dx < 2; ++dx)
			{
				isFree = isFree && isCellFree(blueprint, x + dx, y + dy);
			}
		}
		if (!isFree)
		{
			continue;
		}
		for (int dy = 0; dy < 2; ++dy)
		{
			for (int dx = 0; dx < 2; ++dx)
			{
				blueprint.cells[static_cast<std::size_t>(indexOf(blueprint, x + dx, y + dy))] = Cell::Type::kFactory;
			}
		}
		blueprint.factories.emplace_back(x, y);
		return;
	}
}

std::vector<bool> RandomLevelGenerator::findReachable(const LevelBlueprint& blueprint) const
{
	std::vector<bool> reachable(blueprint.cells.size(), false);
	std::queue<std::pair<int, int>> pending;
	pending.push(blueprint.playerStart);
	reachable[static_cast<std::size_t>(indexOf(blueprint, blueprint.playerStart.first, blueprint.playerStart.second))] = true;
	const std::pair<int, int> steps[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
	while (!pending.empty())
	{
		const std::pair<int, int> current = pending.front();
		pending.pop();
		for (const std::pair<int, int>& step : steps)
		{
			const int x = current.first + step.first;
			const int y = current.second + step.second;
			if (!isCellFree(blueprint, x, y) || reachable[static_cast<std::size_t>(indexOf(blueprint, x, y))])
			{
				continue;
			}
			reachable[static_cast<std::size_t>(indexOf(blueprint, x, y))] = true;
			pending.push({x, y});
		}
	}
	return reachable;
}

void RandomLevelGenerator::wallOffUnreachable(LevelBlueprint& blueprint) const
{
	const std::vector<bool> reachable = findReachable(blueprint);
	for (int y = 0; y < blueprint.height; ++y)
	{
		for (int x = 0; x < blueprint.width; ++x)
		{
			const std::size_t index = static_cast<std::size_t>(indexOf(blueprint, x, y));
			if (isCellFree(blueprint, x, y) && !reachable[index])
			{
				blueprint.cells[index] = Cell::Type::kWall;
			}
		}
	}
}

void RandomLevelGenerator::placeEnemies(LevelBlueprint& blueprint, int levelNumber, Random& random) const
{
	const int enemyCount = std::min(kMaxEnemyCount, kBaseEnemyCount + levelNumber);
	for (int attempt = 0; attempt < kPlacementAttempts * enemyCount
		&& static_cast<int>(blueprint.enemies.size()) < enemyCount; ++attempt)
	{
		const int x = random.nextInt(1, blueprint.width - 2);
		const int y = random.nextInt(1, blueprint.height - 2);
		const bool isFarEnough = std::max(std::abs(x - blueprint.playerStart.first),
			std::abs(y - blueprint.playerStart.second)) >= kMinEnemyDistance;
		const bool isTaken = std::any_of(blueprint.enemies.begin(), blueprint.enemies.end(),
			[x, y](const LevelBlueprint::EnemySpawn& enemy) { return enemy.x == x && enemy.y == y; });
		if (isFarEnough && !isTaken && isCellFree(blueprint, x, y))
		{
			// Ранг врага равен номеру уровня: на поздних уровнях враги сразу сильные.
			blueprint.enemies.push_back({x, y, levelNumber});
		}
	}
	if (blueprint.enemies.empty())
	{
		throw std::logic_error("Could not place enemies on the generated level");
	}
}

bool RandomLevelGenerator::isCellFree(const LevelBlueprint& blueprint, int x, int y) const
{
	if (x < 0 || y < 0 || x >= blueprint.width || y >= blueprint.height)
	{
		return false;
	}
	const Cell::Type type = blueprint.cells[static_cast<std::size_t>(indexOf(blueprint, x, y))];
	return type == Cell::Type::kFloor || type == Cell::Type::kSwamp;
}

int RandomLevelGenerator::indexOf(const LevelBlueprint& blueprint, int x, int y) const
{
	return y * blueprint.width + x;
}
