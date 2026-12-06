#pragma once

#include <string>
#include <vector>

// Модификаторы правил, которые сложность случайно включает в игру.
class RuleSet
{
public:
	RuleSet() = default;
	RuleSet(bool oneAbilityPerTurn, bool randomStatusEachTurn, bool keepStatusesBetweenLevels, bool noUpgrades);

	// Можно использовать только одну способность и только один раз за ход.
	bool isOneAbilityPerTurn() const;
	// Каждый ход к игроку применяется случайный статус.
	bool isRandomStatusEachTurn() const;
	// Статусы не снимаются при переходе на следующий уровень.
	bool isKeepStatusesBetweenLevels() const;
	// При повышении ранга нельзя улучшать способности.
	bool isNoUpgrades() const;

	std::vector<std::string> describe() const;

private:
	bool oneAbilityPerTurn_ = false;
	bool randomStatusEachTurn_ = false;
	bool keepStatusesBetweenLevels_ = false;
	bool noUpgrades_ = false;
};
