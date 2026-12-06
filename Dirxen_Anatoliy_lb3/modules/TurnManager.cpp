#include "TurnManager.h"

namespace
{
	constexpr const char* kAbilityAlreadyUsedMessage = "По правилам игры способность можно использовать один раз за ход.";
}

TurnManager::TurnManager(const AbilityFactory& abilityFactory, Random& random, Logger& logger)
	: abilityFactory_(abilityFactory),
		statusFactory_(random),
		enemyController_(logger),
		logger_(logger)
{
}

void TurnManager::movePlayer(GameState& state, int dx, int dy)
{
	Robot& player = state.getPlayer();
	const Robot::MoveResult result = player.move(dx, dy, state.getLevel().getField());
	state.addMessage(describe(result));
	logMove(state, result, dx, dy);
	finishPlayerAction(state);
	if (player.isAlive() && state.getLevel().getEnemyCount() > 0 && player.getMovePoints() == 0)
	{
		endTurn(state);
	}
}

void TurnManager::useAbility(GameState& state, std::size_t abilityIndex, std::optional<std::pair<int, int>> target)
{
	Robot& player = state.getPlayer();
	if (state.getRules().isOneAbilityPerTurn() && state.isAbilityUsedThisTurn())
	{
		state.addMessage(kAbilityAlreadyUsedMessage);
		logger_.log(LogLevel::kGameError, "Игрок пытается использовать вторую способность за ход");
		return;
	}
	const Robot::UseResult result = player.useAbility(abilityIndex, state.getLevel().getField(), target);
	state.addMessage(describe(result));
	if (result == Robot::UseResult::kUsed)
	{
		state.setAbilityUsedThisTurn(true);
		std::string text = "Игрок применил способность " + player.getAbility(abilityIndex)->getName();
		if (target.has_value())
		{
			text += " на клетку " + position(target->first, target->second);
		}
		logger_.log(LogLevel::kGameInfo, text);
	}
	else
	{
		logger_.log(LogLevel::kGameError, "Способность не применена: " + describe(result));
	}
	finishPlayerAction(state);
}

void TurnManager::finishPlayerAction(GameState& state)
{
	for (const std::string& event : state.getPlayer().takeEvents())
	{
		state.addMessage(event);
	}
	state.getLevel().removeDestroyedEnemies();
}

void TurnManager::endTurn(GameState& state)
{
	logger_.log(LogLevel::kGameInfo, "Игрок завершает ход " + std::to_string(state.getTurn()));
	Robot& player = state.getPlayer();
	Level& level = state.getLevel();
	level.takeEnemiesTurn(enemyController_, player);
	level.runFactories(abilityFactory_, state.getDifficulty().getEnemyStrengthPercent());
	player.endTurn();
	level.endEnemiesTurn();
	if (state.getRules().isRandomStatusEachTurn())
	{
		applyRandomStatus(state);
	}
	finishPlayerAction(state);
	state.nextTurn();
}

std::string TurnManager::describe(Robot::MoveResult result) const
{
	switch (result)
	{
		case Robot::MoveResult::kMoved:
			return "Шаг выполнен.";
		case Robot::MoveResult::kInteracted:
			return "Взаимодействие с роботом выполнено.";
		case Robot::MoveResult::kBlocked:
			return "Туда не пройти.";
		case Robot::MoveResult::kNoMovePoints:
			return "Не хватает очков шагов, закончите ход.";
		case Robot::MoveResult::kNoPower:
			return "Не хватает энергии для взаимодействия.";
		case Robot::MoveResult::kSlowed:
			return "Вы замедлены и не можете передвигаться.";
	}
	return "";
}

std::string TurnManager::describe(Robot::UseResult result) const
{
	switch (result)
	{
		case Robot::UseResult::kUsed:
			return "Способность использована.";
		case Robot::UseResult::kNoSuchAbility:
			return "Нет такой способности.";
		case Robot::UseResult::kNoPower:
			return "Не хватает энергии.";
		case Robot::UseResult::kOverloaded:
			return "Перегрузка: способность не сработала.";
		case Robot::UseResult::kFailed:
			return "Способность не сработала: нет подходящей цели.";
	}
	return "";
}

void TurnManager::logMove(const GameState& state, Robot::MoveResult result, int dx, int dy)
{
	const Robot& player = state.getPlayer();
	const std::string target = position(player.getX() + dx, player.getY() + dy);
	switch (result)
	{
		case Robot::MoveResult::kMoved:
			logger_.log(LogLevel::kGameInfo, "Игрок переместился на " + position(player.getX(), player.getY()));
			break;
		case Robot::MoveResult::kInteracted:
			logger_.log(LogLevel::kGameInfo, "Игрок взаимодействует с роботом на клетке " + target);
			break;
		case Robot::MoveResult::kBlocked:
			if (state.getLevel().getField().isInside(player.getX() + dx, player.getY() + dy))
			{
				logger_.log(LogLevel::kGameError, "Нельзя переместиться на непроходимую клетку " + target);
			}
			else
			{
				logger_.log(LogLevel::kGameError, "Попытка выйти за границу поля: " + target);
			}
			break;
		case Robot::MoveResult::kNoMovePoints:
		case Robot::MoveResult::kNoPower:
		case Robot::MoveResult::kSlowed:
			logger_.log(LogLevel::kGameError, "Ход не выполнен: " + describe(result));
			break;
	}
}

void TurnManager::applyRandomStatus(GameState& state)
{
	state.getPlayer().addStatus(statusFactory_.createCellStatus(statusFactory_.chooseRandomCellStatusName()));
}

std::string TurnManager::position(int x, int y) const
{
	return "(" + std::to_string(x) + ", " + std::to_string(y) + ")";
}
