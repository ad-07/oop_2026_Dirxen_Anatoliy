#pragma once

#include <functional>
#include <istream>
#include <ostream>
#include <string>
#include <vector>

#include "ControlConfig.h"
#include "Dialog.h"
#include "Difficulty.h"
#include "KeyboardInput.h"
#include "Logger.h"
#include "Random.h"
#include "Renderer.h"
#include "AbilityFactory.h"
#include "SaveSystem.h"

// Приложение: главное меню (новая игра, загрузка, управление, журнал, выход) и запуск нужного режима.
class Application
{
public:
	Application(std::istream& input, std::ostream& output, Random& random, Logger& logger);

	void run();

private:
	// Запуск режима: новая игра или (если указан файл сохранения) загрузка.
	using Launcher = std::function<bool(const Difficulty&, const std::string&)>;
	struct Mode
	{
		std::string name;
		std::string title;
		Launcher launch;
	};

	template <typename LevelSource>
	bool play(LevelSource levels, const Difficulty& difficulty, const std::string& savePath);
	std::vector<Mode> createModes();
	bool startNewGame();
	bool loadSavedGame();
	bool launch(const Mode& mode, const Difficulty& difficulty, const std::string& savePath);
	void loadControls(const std::string& path);
	void loadControlsFromMenu();
	void configureLogging();
	std::vector<std::string> describeLogLevels() const;

	Random& random_;
	Logger& logger_;
	ControlConfig controls_;
	KeyboardInput keyboard_;
	Renderer renderer_;
	Dialog dialog_;
	AbilityFactory abilityFactory_;
	SaveSystem saveSystem_;
	std::vector<Difficulty> difficulties_;
	std::vector<Mode> modes_;
};
