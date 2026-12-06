#include "AttackAround.h"

#include <memory>

#include "AbilityContext.h"
#include "Field.h"
#include "Overload.h"
#include "Robot.h"

namespace
{
	constexpr int kCost = 8;
	constexpr int kDamage = 10;
	constexpr int kInitialRadius = 1;
	constexpr int kUpgradeRadiusBonus = 1;
}

AttackAround::AttackAround()
	: radius_(kInitialRadius)
{
}

bool AttackAround::use(AbilityContext& context)
{
	Robot& user = context.getUser();
	bool hasHitAnyone = false;
	for (Robot* target : context.getField().getRobotsInRadius(user.getX(), user.getY(), radius_))
	{
		if (!user.canTarget(*target))
		{
			continue;
		}
		user.attack(*target, kDamage);
		if (target->isAlive())
		{
			target->addStatus(std::make_unique<Overload>());
		}
		hasHitAnyone = true;
	}
	return hasHitAnyone;
}

int AttackAround::getCost() const
{
	return kCost;
}

std::string AttackAround::getName() const
{
	return kName;
}

bool AttackAround::requiresTarget() const
{
	return false;
}

std::string AttackAround::getUpgradeDescription() const
{
	return "Удар вокруг: радиус +" + std::to_string(kUpgradeRadiusBonus) + " (сейчас "
		+ std::to_string(radius_) + ")";
}

void AttackAround::applyUpgrade()
{
	radius_ += kUpgradeRadiusBonus;
}
