#include "EnergyCell.h"

#include "Robot.h"

namespace
{
	constexpr int kPowerAmount = 15;
}

std::string EnergyCell::getName() const
{
	return "Батарея (+" + std::to_string(kPowerAmount) + " энергии)";
}

void EnergyCell::use(Robot& user)
{
	user.setPower(user.getPower() + kPowerAmount);
}
