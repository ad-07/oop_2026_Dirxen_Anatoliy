#include "GameState.h"

#include <stdexcept>

GameState::GameState(std::unique_ptr<Robot> player, std::unique_ptr<Level> level, int levelNumber, int turn,
	const Difficulty& difficulty, const RuleSet& rules)
	: player_(std::move(player)),
		level_(std::move(level)),
		levelNumber_(levelNumber),
		turn_(turn),
		difficulty_(difficulty),
		rules_(rules),
		isAbilityUsedThisTurn_(false)
{
	if (player_ == nullptr || level_ == nullptr || player_->isEnemy() || levelNumber < 1 || turn < 1)
	{
		throw std::invalid_argument("Invalid game state");
	}
	level_->placePlayer(*player_);
}

Robot& GameState::getPlayer()
{
	return *player_;
}

const Robot& GameState::getPlayer() const
{
	return *player_;
}

Level& GameState::getLevel()
{
	return *level_;
}

const Level& GameState::getLevel() const
{
	return *level_;
}

int GameState::getLevelNumber() const
{
	return levelNumber_;
}

int GameState::getTurn() const
{
	return turn_;
}

const Difficulty& GameState::getDifficulty() const
{
	return difficulty_;
}

const RuleSet& GameState::getRules() const
{
	return rules_;
}

void GameState::nextTurn()
{
	++turn_;
	isAbilityUsedThisTurn_ = false;
}

bool GameState::isAbilityUsedThisTurn() const
{
	return isAbilityUsedThisTurn_;
}

void GameState::setAbilityUsedThisTurn(bool isUsed)
{
	isAbilityUsedThisTurn_ = isUsed;
}

void GameState::replaceLevel(std::unique_ptr<Level> level, int levelNumber)
{
	if (level == nullptr || levelNumber < 1)
	{
		throw std::invalid_argument("Invalid level");
	}
	level_ = std::move(level);
	levelNumber_ = levelNumber;
	level_->placePlayer(*player_);
}

void GameState::addMessage(const std::string& message)
{
	messages_.push_back(message);
}

void GameState::clearMessages()
{
	messages_.clear();
}

const std::vector<std::string>& GameState::getMessages() const
{
	return messages_;
}
