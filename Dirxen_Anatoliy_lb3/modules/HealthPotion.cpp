#include "HealthPotion.h"

#include "Robot.h"

namespace
{
	constexpr int kHealAmount = 30;
}

std::string HealthPotion::getName() const
{
	return "Аптечка (+" + std::to_string(kHealAmount) + " здоровья)";
}

void HealthPotion::use(Robot& user)
{
	user.heal(kHealAmount);
}
