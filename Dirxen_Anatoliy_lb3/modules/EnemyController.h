#pragma once

#include <cstddef>
#include <optional>
#include <utility>

class EnemyAbility;
class Logger;
class Field;
class Robot;

class EnemyController
{
public:
	explicit EnemyController(Logger& logger);

	void takeTurn(Robot& enemy, const Robot& player, Field& field) const;

private:
	void useAbilities(Robot& enemy, const Robot& player, Field& field) const;
	// Применяет способность, пока она по её же плану полезна и хватает энергии.
	void useWhileUseful(Robot& enemy, const Robot& player, Field& field, std::size_t abilityIndex,
		const EnemyAbility& behavior) const;

	void moveTowardPlayer(Robot& enemy, const Robot& player, Field& field) const;
	std::optional<std::pair<int, int>> chooseStep(const Robot& enemy, const Robot& player, const Field& field) const;
	bool canStepTo(int x, int y, const Robot& player, const Field& field) const;
	int stepToward(int offset) const;

	Logger& logger_;
};
