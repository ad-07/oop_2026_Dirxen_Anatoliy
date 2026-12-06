#pragma once

#include "AbilityFactory.h"
#include "Choice.h"
#include "Robot.h"
#include "RuleSet.h"

// Составляет выборы для игрока. Выбор ссылается на робота, поэтому действует, пока робот жив.
class ChoiceBuilder
{
public:
	explicit ChoiceBuilder(const AbilityFactory& abilityFactory);

	Choice createStartingAbilityChoice(Robot& player) const;
	// Награда за ранг: новая способность или (если правила разрешают) улучшение имеющейся.
	Choice createRewardChoice(Robot& player, const RuleSet& rules) const;
	Choice createInventoryChoice(Robot& player) const;

private:
	const AbilityFactory& abilityFactory_;
};
