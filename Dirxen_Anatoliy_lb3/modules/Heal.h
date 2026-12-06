#pragma once

#include "AbilityBase.h"
#include "EnemyAbility.h"

// Лечение: восстанавливает здоровье использующему. Лишнее лечение превращается в щит.
class Heal : public AbilityBase, public EnemyAbility
{
public:
	static constexpr const char* kName = "Лечение";

	Heal();

	bool use(AbilityContext& context) override;
	int getCost() const override;
	std::string getName() const override;
	bool requiresTarget() const override;
	std::string getUpgradeDescription() const override;
	std::optional<Plan> plan(const Robot& self, const Robot& player, const Field& field) const override;

protected:
	void applyUpgrade() override;

private:
	int healAmount_;
};
