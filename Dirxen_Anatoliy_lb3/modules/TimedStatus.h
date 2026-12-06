#pragma once

#include "StatusBase.h"

// Статус с ограниченной длительностью в ходах. Общая часть замедления, горения и усиления атаки.
class TimedStatus : public StatusBase
{
public:
	bool isFinished() const override;
	std::vector<int> getState() const override;
	void setState(const std::vector<int>& state) override;

protected:
	explicit TimedStatus(int turnCount);

	int getRemainingTurns() const;
	void extendDuration(int turnCount);
	void decreaseRemainingTurns();

private:
	int remainingTurns_;
};
