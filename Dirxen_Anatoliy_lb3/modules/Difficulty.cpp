#include "Difficulty.h"

#include <stdexcept>

namespace
{
	constexpr int kPercentTotal = 100;
	constexpr int kMinStrengthPercent = 10;
	constexpr int kMaxStrengthPercent = 1000;
}

Difficulty::Difficulty(const std::string& name, int enemyStrengthPercent, int modifierChancePercent)
	: name_(name),
		enemyStrengthPercent_(enemyStrengthPercent),
		modifierChancePercent_(modifierChancePercent)
{
	if (name.empty() || enemyStrengthPercent < kMinStrengthPercent || enemyStrengthPercent > kMaxStrengthPercent
		|| modifierChancePercent < 0 || modifierChancePercent > kPercentTotal)
	{
		throw std::invalid_argument("Invalid difficulty parameters");
	}
}

const std::string& Difficulty::getName() const
{
	return name_;
}

int Difficulty::getEnemyStrengthPercent() const
{
	return enemyStrengthPercent_;
}

int Difficulty::getModifierChancePercent() const
{
	return modifierChancePercent_;
}

RuleSet Difficulty::rollRules(Random& random) const
{
	const bool oneAbilityPerTurn = rollModifier(random);
	const bool randomStatusEachTurn = rollModifier(random);
	const bool keepStatuses = rollModifier(random);
	const bool noUpgrades = rollModifier(random);
	return RuleSet(oneAbilityPerTurn, randomStatusEachTurn, keepStatuses, noUpgrades);
}

bool Difficulty::rollModifier(Random& random) const
{
	return random.nextInt(1, kPercentTotal) <= modifierChancePercent_;
}
