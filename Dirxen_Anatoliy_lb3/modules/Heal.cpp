#include "Heal.h"

#include <algorithm>
#include <memory>

#include "AbilityContext.h"
#include "Robot.h"
#include "Shield.h"

namespace
{
	constexpr int kCost = 5;
	constexpr int kInitialHealAmount = 20;
	constexpr int kUpgradeHealBonus = 10;
	// Враг лечится, когда здоровье не больше половины максимума.
	constexpr int kWoundedHealthDivisor = 2;
}

Heal::Heal()
	: healAmount_(kInitialHealAmount)
{
}

bool Heal::use(AbilityContext& context)
{
	Robot& user = context.getUser();
	const int overflow = std::max(0, user.getHealth() + healAmount_ - user.getMaxHealth());
	user.heal(healAmount_);
	if (overflow > 0)
	{
		user.addStatus(std::make_unique<Shield>(overflow));
	}
	return true;
}

int Heal::getCost() const
{
	return kCost;
}

std::string Heal::getName() const
{
	return kName;
}

bool Heal::requiresTarget() const
{
	return false;
}

std::optional<EnemyAbility::Plan> Heal::plan(const Robot& self, const Robot&, const Field&) const
{
	if (self.getHealth() * kWoundedHealthDivisor <= self.getMaxHealth())
	{
		return Plan{};
	}
	return std::nullopt;
}

std::string Heal::getUpgradeDescription() const
{
	return "Лечение: +" + std::to_string(kUpgradeHealBonus) + " к восстановлению (сейчас "
		+ std::to_string(healAmount_) + ")";
}

void Heal::applyUpgrade()
{
	healAmount_ += kUpgradeHealBonus;
}
