#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Difficulty.h"
#include "Level.h"
#include "Robot.h"
#include "RuleSet.h"

// Всё состояние партии, которое нужно сохранять: робот игрока, текущий уровень, номер уровня и хода,
// сложность и модификаторы. Игровой логики здесь нет.
class GameState
{
public:
	GameState(std::unique_ptr<Robot> player, std::unique_ptr<Level> level, int levelNumber, int turn,
		const Difficulty& difficulty, const RuleSet& rules);

	Robot& getPlayer();
	const Robot& getPlayer() const;
	Level& getLevel();
	const Level& getLevel() const;
	int getLevelNumber() const;
	int getTurn() const;
	const Difficulty& getDifficulty() const;
	const RuleSet& getRules() const;

	void nextTurn();
	// Использовалась ли способность в текущем ходу (нужно для модификатора «одна способность за ход»).
	bool isAbilityUsedThisTurn() const;
	void setAbilityUsedThisTurn(bool isUsed);
	// Переход на следующий уровень: робот игрока становится на старт нового уровня.
	void replaceLevel(std::unique_ptr<Level> level, int levelNumber);

	void addMessage(const std::string& message);
	void clearMessages();
	const std::vector<std::string>& getMessages() const;

private:
	std::unique_ptr<Robot> player_;
	std::unique_ptr<Level> level_;
	int levelNumber_;
	int turn_;
	Difficulty difficulty_;
	RuleSet rules_;
	bool isAbilityUsedThisTurn_;
	std::vector<std::string> messages_;
};
