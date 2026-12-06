#pragma once

#include "TimedStatus.h"

// Временное усиление атаки (даётся предметом).
class AttackBoost : public TimedStatus
{
public:
	static constexpr const char* kName = "Усиление атаки";

	AttackBoost(int turnCount, int attackBonus);

	std::string getName() const override;
	std::string getDescription() const override;
	void merge(const Status& other) override;
	int advanceTurn() override;
	std::vector<int> getState() const override;
	void setState(const std::vector<int>& state) override;
	int modifyAttack(int attack) const override;

private:
	int attackBonus_;
};
