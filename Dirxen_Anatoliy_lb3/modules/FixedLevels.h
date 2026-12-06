#pragma once

#include <string>
#include <vector>

#include "LevelBlueprint.h"
#include "Random.h"

// Источник уровней для Game: фиксированные уровни, которые читаются из файла.
// Формат файла: блок «level» ... «end», внутри строки карты:
//   # - стена, . - пол, ~ - болото, P - старт игрока, E - враг (ранг 1), цифра 1-9 - враг этого ранга,
//   FF/FF - фабрика (квадрат 2x2). Строки, начинающиеся с «;», - комментарии.
class FixedLevels
{
public:
	// Бросает std::runtime_error с описанием ошибки и номером строки, если файл неверный.
	explicit FixedLevels(const std::string& path);

	// Номера уровней начинаются с 1.
	LevelBlueprint getBlueprint(int levelNumber, Random& random) const;
	bool isLast(int levelNumber) const;
	bool isValidLevel(int levelNumber) const;
	std::string getModeName() const;
	int getLevelCount() const;

private:
	using Rows = std::vector<std::string>;

	LevelBlueprint parseLevel(const Rows& rows, int firstLine) const;
	void parseCell(LevelBlueprint& blueprint, const Rows& rows, std::vector<std::vector<bool>>& isFactoryUsed,
		int x, int y, bool& hasPlayer, int firstLine) const;
	[[noreturn]] void fail(int line, const std::string& reason) const;

	std::vector<LevelBlueprint> blueprints_;
};
