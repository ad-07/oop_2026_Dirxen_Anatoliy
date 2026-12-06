#pragma once

#include <optional>
#include <utility>

class Field;
class Robot;

// Интерфейс для способностей, которыми умеют пользоваться вражеские роботы.
// Решение «когда и куда применить» принимает сама способность, поэтому ИИ не знает конкретных видов.
class EnemyAbility
{
public:
	struct Plan
	{
		// Пусто, если способности цель не нужна.
		std::optional<std::pair<int, int>> target;
	};

	virtual ~EnemyAbility() = default;

	// Возвращает план применения или пустое значение, если применять способность сейчас не нужно.
	virtual std::optional<Plan> plan(const Robot& self, const Robot& player, const Field& field) const = 0;
};
