#include "EnemyController.h"

#include <cstdlib>

#include "EnemyAbility.h"
#include "Field.h"
#include "Logger.h"
#include "Robot.h"

EnemyController::EnemyController(Logger& logger)
	: logger_(logger)
{
}

void EnemyController::takeTurn(Robot& enemy, const Robot& player, Field& field) const
{
	useAbilities(enemy, player, field);
	moveTowardPlayer(enemy, player, field);
}

void EnemyController::useAbilities(Robot& enemy, const Robot& player, Field& field) const
{
	for (std::size_t index = 0; index < enemy.getAbilityCount(); ++index)
	{
		const EnemyAbility* behavior = dynamic_cast<const EnemyAbility*>(enemy.getAbility(index));
		if (behavior != nullptr)
		{
			useWhileUseful(enemy, player, field, index, *behavior);
		}
	}
}

void EnemyController::useWhileUseful(Robot& enemy, const Robot& player, Field& field, std::size_t abilityIndex,
	const EnemyAbility& behavior) const
{
	std::optional<EnemyAbility::Plan> plan = behavior.plan(enemy, player, field);
	while (plan.has_value())
	{
		if (enemy.useAbility(abilityIndex, field, plan->target) != Robot::UseResult::kUsed)
		{
			return;
		}
		logger_.log(LogLevel::kGameInfo, "Враг (" + std::to_string(enemy.getX()) + ", " + std::to_string(enemy.getY())
			+ ") применил способность " + enemy.getAbility(abilityIndex)->getName());
		plan = behavior.plan(enemy, player, field);
	}
}

void EnemyController::moveTowardPlayer(Robot& enemy, const Robot& player, Field& field) const
{
	while (enemy.getMovePoints() > 0 && player.isAlive() && enemy.canSee(player.getX(), player.getY()))
	{
		const std::optional<std::pair<int, int>> step = chooseStep(enemy, player, field);
		if (!step.has_value())
		{
			return;
		}
		if (enemy.move(step->first, step->second, field) != Robot::MoveResult::kMoved)
		{
			return;
		}
		logger_.log(LogLevel::kGameInfo, "Враг переместился на (" + std::to_string(enemy.getX()) + ", "
			+ std::to_string(enemy.getY()) + ")");
	}
}

std::optional<std::pair<int, int>> EnemyController::chooseStep(const Robot& enemy, const Robot& player,
	const Field& field) const
{
	const int dx = player.getX() - enemy.getX();
	const int dy = player.getY() - enemy.getY();

	const std::pair<int, int> horizontalStep(stepToward(dx), 0);
	const std::pair<int, int> verticalStep(0, stepToward(dy));
	const bool horizontalFirst = std::abs(dx) >= std::abs(dy);
	const std::pair<int, int> candidates[] = {
		horizontalFirst ? horizontalStep : verticalStep,
		horizontalFirst ? verticalStep : horizontalStep
	};

	for (const std::pair<int, int>& candidate : candidates)
	{
		const bool isStep = candidate.first != 0 || candidate.second != 0;
		if (isStep && canStepTo(enemy.getX() + candidate.first, enemy.getY() + candidate.second, player, field))
		{
			return candidate;
		}
	}
	return std::nullopt;
}

bool EnemyController::canStepTo(int x, int y, const Robot& player, const Field& field) const
{
	return field.isFree(x, y) || field.getRobot(x, y) == &player;
}

int EnemyController::stepToward(int offset) const
{
	if (offset > 0)
	{
		return 1;
	}
	return offset < 0 ? -1 : 0;
}
