#include "RuleSet.h"

RuleSet::RuleSet(bool oneAbilityPerTurn, bool randomStatusEachTurn, bool keepStatusesBetweenLevels, bool noUpgrades)
	: oneAbilityPerTurn_(oneAbilityPerTurn),
		randomStatusEachTurn_(randomStatusEachTurn),
		keepStatusesBetweenLevels_(keepStatusesBetweenLevels),
		noUpgrades_(noUpgrades)
{
}

bool RuleSet::isOneAbilityPerTurn() const
{
	return oneAbilityPerTurn_;
}

bool RuleSet::isRandomStatusEachTurn() const
{
	return randomStatusEachTurn_;
}

bool RuleSet::isKeepStatusesBetweenLevels() const
{
	return keepStatusesBetweenLevels_;
}

bool RuleSet::isNoUpgrades() const
{
	return noUpgrades_;
}

std::vector<std::string> RuleSet::describe() const
{
	std::vector<std::string> lines;
	if (oneAbilityPerTurn_)
	{
		lines.push_back("Одна способность один раз за ход");
	}
	if (randomStatusEachTurn_)
	{
		lines.push_back("Каждый ход на вас накладывается случайный статус");
	}
	if (keepStatusesBetweenLevels_)
	{
		lines.push_back("Статусы не снимаются при переходе на новый уровень");
	}
	if (noUpgrades_)
	{
		lines.push_back("Нельзя улучшать способности при повышении ранга");
	}
	return lines;
}
