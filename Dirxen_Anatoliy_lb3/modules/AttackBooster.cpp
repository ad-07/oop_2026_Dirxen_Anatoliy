#include "AttackBooster.h"

#include <memory>

#include "AttackBoost.h"
#include "Robot.h"

namespace
{
	constexpr int kBoostTurnCount = 3;
	constexpr int kAttackBonus = 10;
}

std::string AttackBooster::getName() const
{
	return "Усилитель атаки (+" + std::to_string(kAttackBonus) + " атаки на "
		+ std::to_string(kBoostTurnCount) + " хода)";
}

void AttackBooster::use(Robot& user)
{
	user.addStatus(std::make_unique<AttackBoost>(kBoostTurnCount, kAttackBonus));
}
