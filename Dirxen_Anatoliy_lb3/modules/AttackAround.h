#pragma once

#include "AbilityBase.h"

// Удар вокруг: урон всем врагам в радиусе и перегрузка.
class AttackAround : public AbilityBase
{
public:
	static constexpr const char* kName = "Удар вокруг";

	AttackAround();

	bool use(AbilityContext& context) override;
	int getCost() const override;
	std::string getName() const override;
	bool requiresTarget() const override;
	std::string getUpgradeDescription() const override;

protected:
	void applyUpgrade() override;

private:
	int radius_;
};
