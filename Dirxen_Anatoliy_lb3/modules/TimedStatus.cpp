#include "TimedStatus.h"

#include <stdexcept>

TimedStatus::TimedStatus(int turnCount)
	: remainingTurns_(turnCount)
{
	if (turnCount <= 0)
	{
		throw std::invalid_argument("Status duration must be positive");
	}
}

bool TimedStatus::isFinished() const
{
	return remainingTurns_ <= 0;
}

int TimedStatus::getRemainingTurns() const
{
	return remainingTurns_;
}

void TimedStatus::extendDuration(int turnCount)
{
	remainingTurns_ += turnCount;
}

void TimedStatus::decreaseRemainingTurns()
{
	--remainingTurns_;
}

std::vector<int> TimedStatus::getState() const
{
	return {remainingTurns_};
}

void TimedStatus::setState(const std::vector<int>& state)
{
	if (state.size() != 1 || state[0] <= 0)
	{
		throw std::invalid_argument("Invalid timed status state");
	}
	remainingTurns_ = state[0];
}
