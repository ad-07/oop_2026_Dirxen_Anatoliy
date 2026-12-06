#include "Slow.h"

Slow::Slow(int turnCount)
	: TimedStatus(turnCount)
{
}

std::string Slow::getName() const
{
	return kName;
}

std::string Slow::getDescription() const
{
	return "Замедление (ходов: " + std::to_string(getRemainingTurns()) + ")";
}

void Slow::merge(const Status& other)
{
	// Тип уже проверен в StatusSet::add, поэтому приведение безопасно.
	extendDuration(static_cast<const Slow&>(other).getRemainingTurns());
}

int Slow::advanceTurn()
{
	decreaseRemainingTurns();
	return 0;
}

bool Slow::blocksMovement() const
{
	return true;
}
