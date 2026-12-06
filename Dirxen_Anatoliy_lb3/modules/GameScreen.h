#pragma once

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "Choice.h"
#include "Field.h"
#include "Robot.h"

// Описание того, что нужно показать игроку. Содержит только данные для чтения.
struct GameScreen
{
	const Field* field = nullptr;
	const Robot* player = nullptr;
	int levelNumber = 1;
	int turn = 1;
	int enemiesLeft = 0;
	std::string difficultyName;
	std::vector<std::string> activeRules;
	const std::vector<std::string>* messages = nullptr;
	// Идёт выбор из списка (способность, награда, предмет).
	const Choice* choice = nullptr;
	// Клетка прицела в координатах поля, если игрок выбирает цель способности.
	std::optional<std::pair<int, int>> cursor;
};
