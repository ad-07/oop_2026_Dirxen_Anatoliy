#include "FixedLevels.h"

#include <cctype>
#include <fstream>
#include <stdexcept>

namespace
{
	constexpr char kCommentMark = ';';
	constexpr int kFactorySize = 2;
}

FixedLevels::FixedLevels(const std::string& path)
{
	std::ifstream file(path);
	if (!file)
	{
		throw std::runtime_error("не удалось открыть файл уровней " + path);
	}
	std::string line;
	int lineNumber = 0;
	int firstLine = 0;
	bool isInsideLevel = false;
	Rows rows;
	while (std::getline(file, line))
	{
		++lineNumber;
		if (!line.empty() && line.back() == '\r')
		{
			line.pop_back();
		}
		if (line.empty() || line[0] == kCommentMark)
		{
			continue;
		}
		if (!isInsideLevel)
		{
			if (line != "level")
			{
				fail(lineNumber, "ожидалось слово level");
			}
			isInsideLevel = true;
			firstLine = lineNumber + 1;
			rows.clear();
		}
		else if (line == "end")
		{
			blueprints_.push_back(parseLevel(rows, firstLine));
			isInsideLevel = false;
		}
		else
		{
			rows.push_back(line);
		}
	}
	if (isInsideLevel)
	{
		fail(lineNumber, "уровень не закончен словом end");
	}
	if (blueprints_.empty())
	{
		throw std::runtime_error("в файле уровней нет ни одного уровня");
	}
}

LevelBlueprint FixedLevels::getBlueprint(int levelNumber, Random&) const
{
	if (levelNumber < 1 || levelNumber > getLevelCount())
	{
		throw std::out_of_range("Level number out of range");
	}
	return blueprints_[static_cast<std::size_t>(levelNumber - 1)];
}

bool FixedLevels::isLast(int levelNumber) const
{
	return levelNumber >= getLevelCount();
}

bool FixedLevels::isValidLevel(int levelNumber) const
{
	return levelNumber >= 1 && levelNumber <= getLevelCount();
}

std::string FixedLevels::getModeName() const
{
	return "fixed";
}

int FixedLevels::getLevelCount() const
{
	return static_cast<int>(blueprints_.size());
}

LevelBlueprint FixedLevels::parseLevel(const Rows& rows, int firstLine) const
{
	LevelBlueprint blueprint;
	blueprint.height = static_cast<int>(rows.size());
	blueprint.width = rows.empty() ? 0 : static_cast<int>(rows[0].size());
	if (blueprint.width < Field::kMinSize || blueprint.height < Field::kMinSize
		|| blueprint.width > Field::kMaxSize || blueprint.height > Field::kMaxSize)
	{
		fail(firstLine, "размер уровня должен быть от " + std::to_string(Field::kMinSize) + " до "
			+ std::to_string(Field::kMaxSize) + " клеток по каждой стороне");
	}
	for (std::size_t row = 0; row < rows.size(); ++row)
	{
		if (static_cast<int>(rows[row].size()) != blueprint.width)
		{
			fail(firstLine + static_cast<int>(row), "строки карты разной длины");
		}
	}
	blueprint.cells.assign(static_cast<std::size_t>(blueprint.width * blueprint.height), Cell::Type::kFloor);
	std::vector<std::vector<bool>> isFactoryUsed(rows.size(), std::vector<bool>(rows[0].size(), false));
	bool hasPlayer = false;
	for (int y = 0; y < blueprint.height; ++y)
	{
		for (int x = 0; x < blueprint.width; ++x)
		{
			parseCell(blueprint, rows, isFactoryUsed, x, y, hasPlayer, firstLine);
		}
	}
	if (!hasPlayer)
	{
		fail(firstLine, "на карте нет стартовой клетки игрока P");
	}
	if (blueprint.enemies.empty())
	{
		fail(firstLine, "на карте нет ни одного врага");
	}
	return blueprint;
}

void FixedLevels::parseCell(LevelBlueprint& blueprint, const Rows& rows,
	std::vector<std::vector<bool>>& isFactoryUsed, int x, int y, bool& hasPlayer, int firstLine) const
{
	const char symbol = rows[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)];
	const int line = firstLine + y;
	Cell::Type& type = blueprint.cells[static_cast<std::size_t>(y * blueprint.width + x)];
	if (symbol == '#')
	{
		type = Cell::Type::kWall;
	}
	else if (symbol == '~')
	{
		type = Cell::Type::kSwamp;
	}
	else if (symbol == 'P')
	{
		if (hasPlayer)
		{
			fail(line, "на карте несколько стартовых клеток игрока");
		}
		hasPlayer = true;
		blueprint.playerStart = {x, y};
	}
	else if (symbol == 'E' || (symbol >= '1' && symbol <= '9'))
	{
		blueprint.enemies.push_back({x, y, symbol == 'E' ? 1 : symbol - '0'});
	}
	else if (symbol == 'F')
	{
		if (isFactoryUsed[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)])
		{
			return;
		}
		for (int dy = 0; dy < kFactorySize; ++dy)
		{
			for (int dx = 0; dx < kFactorySize; ++dx)
			{
				const bool isInside = x + dx < blueprint.width && y + dy < blueprint.height;
				if (!isInside || rows[static_cast<std::size_t>(y + dy)][static_cast<std::size_t>(x + dx)] != 'F'
					|| isFactoryUsed[static_cast<std::size_t>(y + dy)][static_cast<std::size_t>(x + dx)])
				{
					fail(line, "фабрика F должна быть квадратом 2x2");
				}
				isFactoryUsed[static_cast<std::size_t>(y + dy)][static_cast<std::size_t>(x + dx)] = true;
			}
		}
		blueprint.factories.emplace_back(x, y);
	}
	else if (symbol != '.')
	{
		fail(line, std::string("неизвестный символ карты: ") + symbol);
	}
}

void FixedLevels::fail(int line, const std::string& reason) const
{
	throw std::runtime_error("файл уровней, строка " + std::to_string(line) + ": " + reason);
}
