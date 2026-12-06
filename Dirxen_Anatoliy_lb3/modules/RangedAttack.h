#pragma once

#include "AbilityBase.h"

// Дальний удар: урон одному выбранному врагу в радиусе и горение.
class RangedAttack : public AbilityBase
{
public:
	static constexpr const char* kName = "Дальний удар";

	RangedAttack();

	bool use(AbilityContext& context) override;
	int getCost() const override;
	std::string getName() const override;
	bool requiresTarget() const override;
	std::string getUpgradeDescription() const override;

protected:
	void applyUpgrade() override;

private:
	int damage_;
};
