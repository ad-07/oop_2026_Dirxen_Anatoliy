#pragma once

#include <optional>
#include <utility>

class Field;
class Robot;

// Всё, что может понадобиться способности при применении. Способность берёт только нужное ей,
// поэтому в интерфейсе нет лишних параметров-заглушек.
class AbilityContext
{
public:
	AbilityContext(Robot& user, Field& field, std::optional<std::pair<int, int>> target = std::nullopt);

	Robot& getUser() const;
	Field& getField() const;
	bool hasTarget() const;
	// Координаты выбранной клетки; бросает исключение, если цель не выбрана.
	int getTargetX() const;
	int getTargetY() const;

private:
	Robot& user_;
	Field& field_;
	std::optional<std::pair<int, int>> target_;
};
