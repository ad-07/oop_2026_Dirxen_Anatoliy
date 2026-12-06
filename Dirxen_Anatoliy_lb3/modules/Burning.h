#pragma once

#include "TimedStatus.h"

// Горение: наносит урон в конце каждого хода. Несколько горений продлевают длительность.
class Burning : public TimedStatus
{
public:
	static constexpr const char* kName = "Горение";

	Burning(int turnCount, int damagePerTurn);

	std::string getName() const override;
	std::string getDescription() const override;
	void merge(const Status& other) override;
	int advanceTurn() override;
	std::vector<int> getState() const override;
	void setState(const std::vector<int>& state) override;

private:
	int damagePerTurn_;
};
