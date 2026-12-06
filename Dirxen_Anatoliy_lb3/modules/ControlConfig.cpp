#include "ControlConfig.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

ControlConfig::ControlConfig()
{
	resetToDefault();
}

bool ControlConfig::loadFromFile(const std::string& path, std::string& errorMessage)
{
	try
	{
		const std::vector<Binding> bindings = createBindings();
		apply(bindings, readKeys(path, bindings));
		return true;
	}
	catch (const std::runtime_error& error)
	{
		errorMessage = error.what();
		return false;
	}
}

void ControlConfig::resetToDefault()
{
	apply(createBindings(), createDefaultKeys());
}

Command ControlConfig::getCommand(char key) const
{
	const std::map<char, Command>::const_iterator found = commandsByKey_.find(key);
	return found == commandsByKey_.end() ? Command{} : found->second;
}

char ControlConfig::getKey(const Command& command) const
{
	for (const std::pair<const char, Command>& entry : commandsByKey_)
	{
		if (entry.second == command)
		{
			return entry.first;
		}
	}
	return '?';
}

std::vector<ControlConfig::Binding> ControlConfig::createBindings() const
{
	std::vector<Binding> bindings = {
		{"MoveUp", {Command::Type::kMoveUp, 0}},
		{"MoveDown", {Command::Type::kMoveDown, 0}},
		{"MoveLeft", {Command::Type::kMoveLeft, 0}},
		{"MoveRight", {Command::Type::kMoveRight, 0}},
		{"EndTurn", {Command::Type::kEndTurn, 0}},
		{"Inventory", {Command::Type::kOpenInventory, 0}},
		{"NextView", {Command::Type::kNextViewMode, 0}},
		{"Save", {Command::Type::kSave, 0}},
		{"Load", {Command::Type::kLoad, 0}},
		{"Menu", {Command::Type::kMenu, 0}},
		{"Confirm", {Command::Type::kConfirm, 0}},
		{"Cancel", {Command::Type::kCancel, 0}}
	};
	for (int number = 1; number <= kMaxChoice; ++number)
	{
		bindings.push_back({"Choose" + std::to_string(number), {Command::Type::kChoose, number}});
	}
	return bindings;
}

std::map<std::string, char> ControlConfig::createDefaultKeys() const
{
	std::map<std::string, char> keys = {
		{"MoveUp", 'w'}, {"MoveDown", 's'}, {"MoveLeft", 'a'}, {"MoveRight", 'd'},
		{"EndTurn", 'e'}, {"Inventory", 'i'}, {"NextView", 'v'}, {"Save", 'k'},
		{"Load", 'l'}, {"Menu", 'q'}, {"Confirm", 'f'}, {"Cancel", 'x'}
	};
	for (int number = 1; number <= kMaxChoice; ++number)
	{
		keys["Choose" + std::to_string(number)] = static_cast<char>('0' + number);
	}
	return keys;
}

void ControlConfig::apply(const std::vector<Binding>& bindings, const std::map<std::string, char>& keysByName)
{
	std::map<char, Command> newCommands;
	for (const Binding& binding : bindings)
	{
		newCommands[keysByName.at(binding.first)] = binding.second;
	}
	commandsByKey_ = newCommands;
}

std::map<std::string, char> ControlConfig::readKeys(const std::string& path,
	const std::vector<Binding>& bindings) const
{
	std::ifstream file(path);
	if (!file)
	{
		throw std::runtime_error("не удалось открыть файл управления " + path);
	}
	std::map<std::string, char> keysByName;
	std::map<char, std::string> namesByKey;
	std::string line;
	while (std::getline(file, line))
	{
		std::istringstream parser(line);
		std::string name;
		std::string key;
		std::string extra;
		if (!(parser >> name) || name[0] == '#')
		{
			continue;
		}
		if (!(parser >> key) || key.size() != 1 || (parser >> extra))
		{
			throw std::runtime_error("неверная строка управления: " + line);
		}
		bool isKnown = false;
		for (const Binding& binding : bindings)
		{
			isKnown = isKnown || binding.first == name;
		}
		if (!isKnown)
		{
			throw std::runtime_error("неизвестная команда: " + name);
		}
		if (keysByName.count(name) > 0)
		{
			throw std::runtime_error("на команду " + name + " назначено несколько клавиш");
		}
		if (namesByKey.count(key[0]) > 0)
		{
			throw std::runtime_error(std::string("клавиша ") + key + " назначена на команды "
				+ namesByKey[key[0]] + " и " + name);
		}
		keysByName[name] = key[0];
		namesByKey[key[0]] = name;
	}
	for (const Binding& binding : bindings)
	{
		if (keysByName.count(binding.first) == 0)
		{
			throw std::runtime_error("не назначена клавиша для команды " + binding.first);
		}
	}
	return keysByName;
}
