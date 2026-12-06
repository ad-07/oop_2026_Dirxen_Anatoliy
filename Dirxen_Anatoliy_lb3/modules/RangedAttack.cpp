#include "RangedAttack.h"

#include <memory>

#include "Burning.h"
#include "AbilityContext.h"
#include "Field.h"
#include "Robot.h"

namespace
{
	constexpr int kCost = 10;
	constexpr int kRadius = 3;
	constexpr int kInitialDamage = 15;
	constexpr int kUpgradeDamageBonus = 5;
	constexpr int kBurnTurnCount = 3;
	constexpr int kBurnDamage = 3;
}

RangedAttack::RangedAttack()
	: damage_(kInitialDamage)
{
}

bool RangedAttack::use(AbilityContext& context)
{
	if (!context.hasTarget())
	{
		return false;
	}
	Robot& user = context.getUser();
	const int targetX = context.getTargetX();
	const int targetY = context.getTargetY();
	Robot* target = context.getField().getRobot(targetX, targetY);
	if (target == nullptr || !user.canTarget(*target))
	{
		return false;
	}
	if (user.distanceTo(targetX, targetY) > kRadius)
	{
		return false;
	}
	user.attack(*target, damage_);
	if (target->isAlive())
	{
		target->addStatus(std::make_unique<Burning>(kBurnTurnCount, kBurnDamage));
	}
	return true;
}

int RangedAttack::getCost() const
{
	return kCost;
}

std::string RangedAttack::getName() const
{
	return kName;
}

bool RangedAttack::requiresTarget() const
{
	return true;
}

std::string RangedAttack::getUpgradeDescription() const
{
	return "Дальний удар: урон +" + std::to_string(kUpgradeDamageBonus) + " (сейчас "
		+ std::to_string(damage_) + ")";
}

void RangedAttack::applyUpgrade()
{
	damage_ += kUpgradeDamageBonus;
}
