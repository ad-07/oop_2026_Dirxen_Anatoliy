#pragma once

#include "AbilityBase.h"
#include "EnemyAbility.h"

// Телепортация: перемещение на свободную проходимую клетку в радиусе.
class Teleport : public AbilityBase, public EnemyAbility
{
public:
	static constexpr const char* kName = "Телепортация";

	Teleport();

	bool use(AbilityContext& context) override;
	int getCost() const override;
	std::string getName() const override;
	bool requiresTarget() const override;
	std::string getUpgradeDescription() const override;
	std::optional<Plan> plan(const Robot& self, const Robot& player, const Field& field) const override;

protected:
	void applyUpgrade() override;

private:
	static constexpr int kRadius = 5;

	int cost_;
};
