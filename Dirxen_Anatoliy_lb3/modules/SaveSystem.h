#pragma once

#include <iosfwd>
#include <memory>
#include <string>

#include "AbilityFactory.h"
#include "GameState.h"
#include "Logger.h"
#include "Random.h"
#include "StatusFactory.h"

// Сохранение и загрузка партии. Работает только с GameState и ничего не знает о классе Game.
// Любая ошибка (нет файла, неверные данные) приводит к исключению std::runtime_error с причиной;
// при этом ни текущая партия, ни генератор случайных чисел не меняются.
class SaveSystem
{
public:
	struct LoadedGame
	{
		std::unique_ptr<GameState> state;
		// Состояние генератора случайных чисел; применяется только после успешной замены партии.
		std::string randomState;
	};

	SaveSystem(Random& random, const AbilityFactory& abilityFactory, Logger& logger);

	void save(const GameState& state, const std::string& modeName, const Random& random, const std::string& path);
	// modeName - режим, в котором загружаем; сохранения другого режима отклоняются.
	LoadedGame load(const std::string& path, const std::string& modeName);
	// Режим игры, записанный в сохранении (чтобы выбрать подходящий Game из главного меню).
	std::string readModeName(const std::string& path);

private:
	void writeState(std::ostream& output, const GameState& state, const std::string& modeName, const Random& random) const;
	void writeField(std::ostream& output, const Level& level) const;
	void writeRobot(std::ostream& output, const Robot& robot) const;
	LoadedGame readState(std::istream& input, const std::string& modeName);
	void readField(std::istream& input, Level& level);
	std::unique_ptr<Level> readLevel(std::istream& input);
	std::unique_ptr<Robot> readRobot(std::istream& input);
	void readAbilities(std::istream& input, Robot& robot);
	void readStatuses(std::istream& input, Robot& robot);
	void readItems(std::istream& input, Robot& robot);
	std::string readModeName(std::istream& input) const;
	template <typename Value>
	Value readValue(std::istream& input, const std::string& what) const;
	std::string readText(std::istream& input, const std::string& what) const;
	void expectWord(std::istream& input, const std::string& word) const;

	Random& random_;
	const AbilityFactory& abilityFactory_;
	StatusFactory statusFactory_;
	Logger& logger_;
};
