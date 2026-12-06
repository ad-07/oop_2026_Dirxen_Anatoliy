#include "Burning.h"

#include <stdexcept>

Burning::Burning(int turnCount, int damagePerTurn)
	: TimedStatus(turnCount), damagePerTurn_(damagePerTurn)
{
	if (damagePerTurn <= 0)
	{
		throw std::invalid_argument("Burning damage must be positive");
	}
}

std::string Burning::getName() const
{
	return kName;
}

std::string Burning::getDescription() const
{
	return "Горение (ходов: " + std::to_string(getRemainingTurns())
		+ ", урон: " + std::to_string(damagePerTurn_) + ")";
}

void Burning::merge(const Status& other)
{
	// Тип уже проверен в StatusSet::add, поэтому приведение безопасно.
	extendDuration(static_cast<const Burning&>(other).getRemainingTurns());
}

int Burning::advanceTurn()
{
	if (isFinished())
	{
		return 0;
	}
	decreaseRemainingTurns();
	return damagePerTurn_;
}

std::vector<int> Burning::getState() const
{
	std::vector<int> state = TimedStatus::getState();
	state.push_back(damagePerTurn_);
	return state;
}

void Burning::setState(const std::vector<int>& state)
{
	if (state.size() != 2 || state[1] <= 0)
	{
		throw std::invalid_argument("Invalid burning state");
	}
	TimedStatus::setState({state[0]});
	damagePerTurn_ = state[1];
}
