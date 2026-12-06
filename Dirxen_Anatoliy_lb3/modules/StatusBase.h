#pragma once

#include "Status.h"

// Нейтральные реализации хуков: конкретный статус переопределяет только то, что ему нужно.
class StatusBase : public Status
{
public:
	void onApply(Robot& target) override;
	int advanceTurn() override;
	bool blocksMovement() const override;
	bool tryBlockAbility() override;
	int absorbDamage(int damage) override;
	int modifyAttack(int attack) const override;
	std::vector<int> getState() const override;
	void setState(const std::vector<int>& state) override;
};
