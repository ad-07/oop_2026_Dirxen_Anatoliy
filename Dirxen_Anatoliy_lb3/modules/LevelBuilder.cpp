#include "LevelBuilder.h"

#include <stdexcept>

namespace
{
	constexpr int kPercentTotal = 100;
	constexpr int kFactoryProductionPeriod = 6;

	constexpr int kPlayerHealth = 100;
	constexpr int kPlayerAttack = 20;
	constexpr int kPlayerPower = 30;
	constexpr int kPlayerXpNextLevel = 40;
	constexpr int kPlayerSpeed = 3;
	constexpr int kPlayerVision = 3;

	constexpr int kEnemyHealth = 40;
	constexpr int kEnemyAttack = 8;
	constexpr int kEnemyPower = 20;
	constexpr int kEnemyXpNextLevel = 50;
	constexpr int kEnemySpeed = 2;
	constexpr int kEnemyVision = 4;
}

LevelBuilder::LevelBuilder(Random& random, const AbilityFactory& abilityFactory)
	: random_(random), abilityFactory_(abilityFactory)
{
}

std::unique_ptr<Level> LevelBuilder::build(const LevelBlueprint& blueprint, const Difficulty& difficulty) const
{
	if (blueprint.cells.size() != static_cast<std::size_t>(blueprint.width * blueprint.height))
	{
		throw std::invalid_argument("Blueprint has a wrong number of cells");
	}
	std::unique_ptr<Level> level = std::make_unique<Level>(blueprint.width, blueprint.height, random_);
	Field& field = level->getField();
	for (int y = 0; y < blueprint.height; ++y)
	{
		for (int x = 0; x < blueprint.width; ++x)
		{
			// Клетки фабрик займёт сама фабрика ниже, поэтому сейчас они обычный пол.
			Cell::Type type = blueprint.cells[static_cast<std::size_t>(y * blueprint.width + x)];
			field.setCellType(x, y, type == Cell::Type::kFactory ? Cell::Type::kFloor : type);
		}
	}
	for (const std::pair<int, int>& position : blueprint.factories)
	{
		level->addFactory(Factory(position.first, position.second, kFactoryProductionPeriod));
	}
	if (!field.isFree(blueprint.playerStart.first, blueprint.playerStart.second))
	{
		throw std::invalid_argument("Player start must be a free cell");
	}
	for (const LevelBlueprint::EnemySpawn& spawn : blueprint.enemies)
	{
		if (spawn.x == blueprint.playerStart.first && spawn.y == blueprint.playerStart.second)
		{
			throw std::invalid_argument("Enemy cannot start on the player's cell");
		}
		level->addEnemy(createEnemy(spawn, difficulty));
	}
	field.generateCellStatuses(blueprint.noStatusPercent, blueprint.oneStatusPercent);
	return level;
}

std::unique_ptr<Robot> LevelBuilder::createPlayer(int startX, int startY) const
{
	return std::make_unique<Robot>(kPlayerHealth, kPlayerAttack, kPlayerPower, kPlayerXpNextLevel,
		kPlayerSpeed, kPlayerVision, false, startX, startY);
}

std::unique_ptr<Robot> LevelBuilder::createEnemy(const LevelBlueprint::EnemySpawn& spawn,
	const Difficulty& difficulty) const
{
	const int strengthPercent = difficulty.getEnemyStrengthPercent();
	std::unique_ptr<Robot> enemy = std::make_unique<Robot>(kEnemyHealth * strengthPercent / kPercentTotal,
		kEnemyAttack * strengthPercent / kPercentTotal, kEnemyPower, kEnemyXpNextLevel, kEnemySpeed,
		kEnemyVision, true, spawn.x, spawn.y);
	enemy->raiseLevelTo(spawn.rank);
	enemy->addAbility(abilityFactory_.createRandomEnemyAbility());
	return enemy;
}
