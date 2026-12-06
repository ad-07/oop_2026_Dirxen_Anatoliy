#include "AttackBoost.h"

#include <algorithm>
#include <stdexcept>

AttackBoost::AttackBoost(int turnCount, int attackBonus)
	: TimedStatus(turnCount), attackBonus_(attackBonus)
{
	if (attackBonus <= 0)
	{
		throw std::invalid_argument("Attack bonus must be positive");
	}
}

std::string AttackBoost::getName() const
{
	return kName;
}

std::string AttackBoost::getDescription() const
{
	return "Усиление атаки +" + std::to_string(attackBonus_)
		+ " (ходов: " + std::to_string(getRemainingTurns()) + ")";
}

void AttackBoost::merge(const Status& other)
{
	// Тип уже проверен в StatusSet::add, поэтому приведение безопасно.
	const AttackBoost& otherBoost = static_cast<const AttackBoost&>(other);
	extendDuration(otherBoost.getRemainingTurns());
	attackBonus_ = std::max(attackBonus_, otherBoost.attackBonus_);
}

int AttackBoost::advanceTurn()
{
	decreaseRemainingTurns();
	return 0;
}

int AttackBoost::modifyAttack(int attack) const
{
	return attack + attackBonus_;
}

std::vector<int> AttackBoost::getState() const
{
	std::vector<int> state = TimedStatus::getState();
	state.push_back(attackBonus_);
	return state;
}

void AttackBoost::setState(const std::vector<int>& state)
{
	if (state.size() != 2 || state[1] <= 0)
	{
		throw std::invalid_argument("Invalid attack boost state");
	}
	TimedStatus::setState({state[0]});
	attackBonus_ = state[1];
}
