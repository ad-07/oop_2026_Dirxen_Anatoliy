#pragma once

#include "TimedStatus.h"

// Замедление: запрещает передвижение, пока не закончатся ходы. Несколько замедлений складывают длительность.
class Slow : public TimedStatus
{
public:
	static constexpr const char* kName = "Замедление";

	explicit Slow(int turnCount);

	std::string getName() const override;
	std::string getDescription() const override;
	void merge(const Status& other) override;
	int advanceTurn() override;
	bool blocksMovement() const override;
};
