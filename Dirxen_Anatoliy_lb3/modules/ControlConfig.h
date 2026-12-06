#pragma once

#include <map>
#include <string>
#include <utility>
#include <vector>

#include "Command.h"

// Соответствие клавиш командам. По умолчанию действует стандартное управление,
// его можно заменить настройкой из файла (строки вида «MoveUp w»).
class ControlConfig
{
public:
	static constexpr int kMaxChoice = 9;

	ControlConfig();

	// Загружает управление из файла. При любой ошибке (нет файла, неизвестная команда,
	// не на все команды назначена клавиша, клавиша на несколько команд, несколько клавиш
	// на одну команду) остаётся прежнее управление, а причина записывается в errorMessage.
	bool loadFromFile(const std::string& path, std::string& errorMessage);
	// Возвращает вид по умолчанию.
	void resetToDefault();

	Command getCommand(char key) const;
	// Клавиша команды для подсказок на экране.
	char getKey(const Command& command) const;

private:
	using Binding = std::pair<std::string, Command>;

	std::vector<Binding> createBindings() const;
	std::map<std::string, char> createDefaultKeys() const;
	void apply(const std::vector<Binding>& bindings, const std::map<std::string, char>& keysByName);
	std::map<std::string, char> readKeys(const std::string& path, const std::vector<Binding>& bindings) const;

	std::map<char, Command> commandsByKey_;
};
