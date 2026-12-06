#include "Teleport.h"

#include "AbilityContext.h"
#include "Field.h"
#include "Robot.h"

namespace
{
	constexpr int kInitialCost = 10;
	constexpr int kUpgradeCostReduction = 2;
}

Teleport::Teleport()
	: cost_(kInitialCost)
{
}

bool Teleport::use(AbilityContext& context)
{
	if (!context.hasTarget())
	{
		return false;
	}
	Robot& user = context.getUser();
	if (user.distanceTo(context.getTargetX(), context.getTargetY()) > kRadius)
	{
		return false;
	}
	return user.teleportTo(context.getTargetX(), context.getTargetY(), context.getField());
}

int Teleport::getCost() const
{
	return cost_;
}

std::string Teleport::getName() const
{
	return kName;
}

bool Teleport::requiresTarget() const
{
	return true;
}

std::optional<EnemyAbility::Plan> Teleport::plan(const Robot& self, const Robot& player, const Field& field) const
{
	if (!player.isAlive() || !self.canSee(player.getX(), player.getY()))
	{
		return std::nullopt;
	}
	int bestDistance = self.distanceTo(player.getX(), player.getY());
	if (bestDistance <= 1)
	{
		return std::nullopt;
	}
	std::optional<std::pair<int, int>> bestDestination;
	for (int y = self.getY() - kRadius; y <= self.getY() + kRadius; ++y)
	{
		for (int x = self.getX() - kRadius; x <= self.getX() + kRadius; ++x)
		{
			const int distanceToPlayer = player.distanceTo(x, y);
			if (distanceToPlayer < bestDistance && field.isFree(x, y))
			{
				bestDistance = distanceToPlayer;
				bestDestination = std::make_pair(x, y);
			}
		}
	}
	if (!bestDestination.has_value())
	{
		return std::nullopt;
	}
	return Plan{bestDestination};
}

std::string Teleport::getUpgradeDescription() const
{
	return "Телепортация: стоимость энергии -" + std::to_string(kUpgradeCostReduction) + " (сейчас "
		+ std::to_string(cost_) + ")";
}

void Teleport::applyUpgrade()
{
	cost_ -= kUpgradeCostReduction;
}
