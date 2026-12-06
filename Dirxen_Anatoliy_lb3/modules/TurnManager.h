#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <utility>

#include "AbilityFactory.h"
#include "EnemyController.h"
#include "GameState.h"
#include "Logger.h"
#include "Random.h"
#include "StatusFactory.h"

// Правила хода: действия игрока, ход врагов и фабрик, конец хода. Результаты записываются
// в сообщения состояния и в журнал. Ввода и вывода здесь нет.
class TurnManager
{
public:
	TurnManager(const AbilityFactory& abilityFactory, Random& random, Logger& logger);

	// Шаг или взаимодействие с роботом на соседней клетке. Когда очки шагов кончаются, ход заканчивается сам.
	void movePlayer(GameState& state, int dx, int dy);
	// target - клетка поля; для способностей без цели пусто.
	void useAbility(GameState& state, std::size_t abilityIndex, std::optional<std::pair<int, int>> target);
	// Общие действия после любого действия игрока: события робота в сообщения, удаление уничтоженных врагов.
	void finishPlayerAction(GameState& state);
	void endTurn(GameState& state);

private:
	std::string describe(Robot::MoveResult result) const;
	std::string describe(Robot::UseResult result) const;
	void logMove(const GameState& state, Robot::MoveResult result, int dx, int dy);
	void applyRandomStatus(GameState& state);
	std::string position(int x, int y) const;

	const AbilityFactory& abilityFactory_;
	StatusFactory statusFactory_;
	EnemyController enemyController_;
	Logger& logger_;
};
