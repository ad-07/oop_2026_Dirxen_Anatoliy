#pragma once

#include <string>

#include "Random.h"
#include "RuleSet.h"

// Сложность игры: сила вражеских роботов и вероятность каждого модификатора правил.
class Difficulty
{
public:
	Difficulty(const std::string& name, int enemyStrengthPercent, int modifierChancePercent);

	const std::string& getName() const;
	int getEnemyStrengthPercent() const;
	int getModifierChancePercent() const;

	// Каждый модификатор включается независимо с вероятностью getModifierChancePercent().
	RuleSet rollRules(Random& random) const;

private:
	bool rollModifier(Random& random) const;

	std::string name_;
	int enemyStrengthPercent_;
	int modifierChancePercent_;
};
