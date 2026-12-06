#include "Application.h"

#include <exception>
#include <fstream>
#include <set>

#include "FixedLevels.h"
#include "Game.h"
#include "GameSession.h"
#include "InfiniteLevels.h"
#include "RandomLevels.h"

namespace
{
	constexpr const char* kControlsPath = "controls.txt";
	constexpr const char* kLevelsPath = "levels.txt";
	constexpr int kShortGameLevels = 3;
	constexpr int kLongGameLevels = 5;
}

Application::Application(std::istream& input, std::ostream& output, Random& random, Logger& logger)
	: random_(random),
		logger_(logger),
		keyboard_(input, controls_),
		renderer_(output, controls_),
		dialog_(input, renderer_),
		abilityFactory_(random),
		saveSystem_(random, abilityFactory_, logger),
		difficulties_{Difficulty("Лёгкая", 80, 0), Difficulty("Обычная", 100, 15), Difficulty("Сложная", 130, 40)},
		modes_(createModes())
{
}

void Application::run()
{
	logger_.log(LogLevel::kProgramInfo, "Программа запущена");
	if (std::ifstream(kControlsPath).good())
	{
		loadControls(kControlsPath);
	}
	const std::vector<std::string> items = {"Новая игра", "Загрузить игру", "Загрузить настройки управления",
		"Настройки журнала", "Выход"};
	bool isInputClosed = false;
	while (!isInputClosed)
	{
		const std::optional<std::size_t> choice = dialog_.askChoice("Главное меню", items);
		if (!choice.has_value())
		{
			break;
		}
		switch (*choice)
		{
			case 0:
				isInputClosed = startNewGame();
				break;
			case 1:
				isInputClosed = loadSavedGame();
				break;
			case 2:
				loadControlsFromMenu();
				break;
			case 3:
				configureLogging();
				break;
			default:
				logger_.log(LogLevel::kProgramInfo, "Выход из программы");
				return;
		}
	}
	logger_.log(LogLevel::kProgramInfo, "Ввод закончен, выход из программы");
}

template <typename LevelSource>
bool Application::play(LevelSource levels, const Difficulty& difficulty, const std::string& savePath)
{
	Game<LevelSource> game(std::move(levels), difficulty, random_, logger_);
	GameSession<LevelSource> session(game, saveSystem_, random_, dialog_, keyboard_, renderer_);
	if (!savePath.empty())
	{
		session.load(savePath);
	}
	return session.run();
}

std::vector<Application::Mode> Application::createModes()
{
	return {
		{"fixed", "Уровни из файла",
			[this](const Difficulty& difficulty, const std::string& savePath)
			{
				const std::optional<std::string> path = dialog_.askText("Файл уровней", kLevelsPath);
				return path.has_value() && play(FixedLevels(*path), difficulty, savePath);
			}},
		{RandomLevels<kShortGameLevels>().getModeName(), "Случайные уровни (3)",
			[this](const Difficulty& difficulty, const std::string& savePath)
			{
				return play(RandomLevels<kShortGameLevels>(), difficulty, savePath);
			}},
		{RandomLevels<kLongGameLevels>().getModeName(), "Случайные уровни (5)",
			[this](const Difficulty& difficulty, const std::string& savePath)
			{
				return play(RandomLevels<kLongGameLevels>(), difficulty, savePath);
			}},
		{"infinite", "Бесконечная игра",
			[this](const Difficulty& difficulty, const std::string& savePath)
			{
				return play(InfiniteLevels(), difficulty, savePath);
			}}
	};
}

bool Application::startNewGame()
{
	std::vector<std::string> modeTitles;
	for (const Mode& mode : modes_)
	{
		modeTitles.push_back(mode.title);
	}
	std::vector<std::string> difficultyTitles;
	for (const Difficulty& difficulty : difficulties_)
	{
		difficultyTitles.push_back(difficulty.getName());
	}
	const std::optional<std::size_t> modeIndex = dialog_.askChoice("Режим игры", modeTitles);
	if (!modeIndex.has_value())
	{
		return true;
	}
	const std::optional<std::size_t> difficultyIndex = dialog_.askChoice("Сложность", difficultyTitles);
	if (!difficultyIndex.has_value())
	{
		return true;
	}
	logger_.log(LogLevel::kProgramInfo, "Новая игра: " + modes_[*modeIndex].title + ", сложность "
		+ difficulties_[*difficultyIndex].getName());
	return launch(modes_[*modeIndex], difficulties_[*difficultyIndex], "");
}

bool Application::loadSavedGame()
{
	const std::optional<std::string> path = dialog_.askText("Файл загрузки", GameSession<InfiniteLevels>::kDefaultSavePath);
	if (!path.has_value())
	{
		return true;
	}
	try
	{
		const std::string modeName = saveSystem_.readModeName(*path);
		for (const Mode& mode : modes_)
		{
			if (mode.name == modeName)
			{
				// Сложность и правила берутся из сохранения, здесь нужна лишь заготовка для создания игры.
				return launch(mode, difficulties_[1], *path);
			}
		}
		throw std::runtime_error("неизвестный режим игры в сохранении: " + modeName);
	}
	catch (const std::exception& error)
	{
		logger_.log(LogLevel::kProgramError, std::string("Не удалось загрузиться: ") + error.what());
		dialog_.showText(std::string("Ошибка загрузки: ") + error.what());
		return false;
	}
}

bool Application::launch(const Mode& mode, const Difficulty& difficulty, const std::string& savePath)
{
	try
	{
		const bool isInputClosed = mode.launch(difficulty, savePath);
		logger_.log(LogLevel::kProgramInfo, "Возврат в главное меню");
		return isInputClosed;
	}
	catch (const std::exception& error)
	{
		logger_.log(LogLevel::kProgramError, std::string("Не удалось запустить игру: ") + error.what());
		dialog_.showText(std::string("Ошибка: ") + error.what());
		return false;
	}
}

void Application::loadControls(const std::string& path)
{
	std::string error;
	if (controls_.loadFromFile(path, error))
	{
		logger_.log(LogLevel::kProgramInfo, "Загружено управление из файла " + path);
		dialog_.showText("Управление загружено из файла " + path + ".");
		return;
	}
	controls_.resetToDefault();
	logger_.log(LogLevel::kProgramError, "Настройка управления " + path + " неверна: " + error);
	dialog_.showText("Настройка управления не принята (" + error + "). Используется управление по умолчанию.");
}

void Application::loadControlsFromMenu()
{
	const std::optional<std::string> path = dialog_.askText("Файл управления", kControlsPath);
	if (path.has_value())
	{
		loadControls(*path);
	}
}

std::vector<std::string> Application::describeLogLevels() const
{
	const std::set<LogLevel>& enabled = logger_.getEnabledLevels();
	const std::vector<std::pair<LogLevel, std::string>> levels = {
		{LogLevel::kProgramInfo, "Информация о программе"},
		{LogLevel::kGameInfo, "Информация об игре"},
		{LogLevel::kProgramError, "Ошибки программы"},
		{LogLevel::kGameError, "Ошибки в игре"}
	};
	std::vector<std::string> items;
	for (const auto& level : levels)
	{
		items.push_back(std::string(enabled.count(level.first) ? "[x] " : "[ ] ") + level.second);
	}
	items.push_back("Назад");
	return items;
}

void Application::configureLogging()
{
	const std::vector<LogLevel> levels = {LogLevel::kProgramInfo, LogLevel::kGameInfo, LogLevel::kProgramError,
		LogLevel::kGameError};
	while (true)
	{
		const std::optional<std::size_t> choice = dialog_.askChoice("Журнал: нажмите номер, чтобы включить или выключить",
			describeLogLevels());
		if (!choice.has_value() || *choice >= levels.size())
		{
			return;
		}
		std::set<LogLevel> enabled = logger_.getEnabledLevels();
		if (enabled.erase(levels[*choice]) == 0)
		{
			enabled.insert(levels[*choice]);
		}
		logger_.setEnabledLevels(enabled);
	}
}
