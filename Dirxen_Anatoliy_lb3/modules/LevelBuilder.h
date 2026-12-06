#pragma once

#include <memory>

#include "AbilityFactory.h"
#include "Difficulty.h"
#include "Level.h"
#include "LevelBlueprint.h"
#include "Random.h"
#include "Robot.h"

// Создаёт игровые объекты по описанию уровня: уровень с врагами и фабриками и робота игрока.
class LevelBuilder
{
public:
	LevelBuilder(Random& random, const AbilityFactory& abilityFactory);

	std::unique_ptr<Level> build(const LevelBlueprint& blueprint, const Difficulty& difficulty) const;
	std::unique_ptr<Robot> createPlayer(int startX, int startY) const;

private:
	std::unique_ptr<Robot> createEnemy(const LevelBlueprint::EnemySpawn& spawn, const Difficulty& difficulty) const;

	Random& random_;
	const AbilityFactory& abilityFactory_;
};
