#pragma once

#include <exception>
#include <sstream>
#include <string>
#include <utility>

#include "CommandSource.h"
#include "Dialog.h"
#include "Game.h"
#include "GameView.h"
#include "Logger.h"
#include "Random.h"
#include "SaveSystem.h"

// Один сеанс игры: запускает Game и обрабатывает то, что лежит вне игры, - сохранение, загрузку,
// выход в меню и конец партии. Game о файлах ничего не знает.
template <typename LevelSource>
class GameSession
{
public:
	static constexpr const char* kDefaultSavePath = "savegame.txt";

	GameSession(Game<LevelSource>& game, SaveSystem& saveSystem, Random& random, Dialog& dialog,
		CommandSource& input, GameView& view)
		: game_(game), saveSystem_(saveSystem), random_(random), dialog_(dialog), input_(input), view_(view)
	{
	}

	// Играет до выхода в меню или конца партии. Возвращает true, если ввод закончился.
	bool run()
	{
		while (true)
		{
			switch (game_.run(input_, view_))
			{
				case Game<LevelSource>::Outcome::kSaveRequested:
					saveGame();
					break;
				case Game<LevelSource>::Outcome::kLoadRequested:
					loadGameWithQuestion();
					break;
				case Game<LevelSource>::Outcome::kVictory:
					dialog_.showGameOver(true);
					return false;
				case Game<LevelSource>::Outcome::kDefeat:
					dialog_.showGameOver(false);
					return false;
				case Game<LevelSource>::Outcome::kMenu:
					return false;
				case Game<LevelSource>::Outcome::kQuit:
					return true;
			}
		}
	}

	// Загружает партию из файла. При любой ошибке бросает исключение, а партия и генератор не меняются.
	void load(const std::string& path)
	{
		SaveSystem::LoadedGame loaded = saveSystem_.load(path, game_.getModeName());
		game_.restore(std::move(loaded.state));
		std::istringstream randomState(loaded.randomState);
		random_.load(randomState);
	}

private:
	void saveGame()
	{
		const std::optional<std::string> path = dialog_.askText("Файл для сохранения", kDefaultSavePath);
		if (!path.has_value())
		{
			return;
		}
		try
		{
			saveSystem_.save(game_.getState(), game_.getModeName(), random_, *path);
			dialog_.showText("Игра сохранена.");
		}
		catch (const std::exception& error)
		{
			dialog_.showText(std::string("Ошибка сохранения: ") + error.what());
		}
	}

	void loadGameWithQuestion()
	{
		const std::optional<std::string> path = dialog_.askText("Файл для загрузки", kDefaultSavePath);
		if (!path.has_value())
		{
			return;
		}
		try
		{
			load(*path);
			dialog_.showText("Игра загружена.");
		}
		catch (const std::exception& error)
		{
			dialog_.showText(std::string("Ошибка загрузки: ") + error.what() + ". Текущая игра не изменена.");
		}
	}

	Game<LevelSource>& game_;
	SaveSystem& saveSystem_;
	Random& random_;
	Dialog& dialog_;
	CommandSource& input_;
	GameView& view_;
};
