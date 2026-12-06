#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

#include "AbilityFactory.h"
#include "ChoiceBuilder.h"
#include "Command.h"
#include "CommandSource.h"
#include "Difficulty.h"
#include "GameScreen.h"
#include "GameState.h"
#include "GameView.h"
#include "LevelBuilder.h"
#include "Logger.h"
#include "Random.h"
#include "TurnManager.h"

// Игра - шаблонный класс, отвечающий за игровой цикл: инициализацию, переходы между уровнями и завершение.
// Параметр шаблона - источник уровней (FixedLevels, RandomLevels<N>, InfiniteLevels). Он должен уметь:
//   LevelBlueprint getBlueprint(int levelNumber, Random& random) const;  // номера с 1
//   bool isLast(int levelNumber) const;         // после этого уровня игра выиграна
//   bool isValidLevel(int levelNumber) const;   // такой уровень есть в этом режиме
//   std::string getModeName() const;
// Игра ничего не читает и не печатает сама: команды приходят из CommandSource, а на экран
// описание ситуации уходит в GameView.
template <typename LevelSource>
class Game
{
public:
	enum class Outcome
	{
		kVictory,
		kDefeat,
		kMenu,
		kSaveRequested,
		kLoadRequested,
		// Команды закончились (например, закрыт ввод).
		kQuit
	};

	Game(LevelSource levels, const Difficulty& difficulty, Random& random, Logger& logger)
		: random_(random),
			logger_(logger),
			levels_(std::move(levels)),
			abilityFactory_(random),
			builder_(random, abilityFactory_),
			turns_(abilityFactory_, random, logger),
			choices_(abilityFactory_)
	{
		const RuleSet rules = difficulty.rollRules(random_);
		const LevelBlueprint blueprint = levels_.getBlueprint(kFirstLevel, random_);
		std::unique_ptr<Robot> player = builder_.createPlayer(blueprint.playerStart.first, blueprint.playerStart.second);
		state_ = std::make_unique<GameState>(std::move(player), builder_.build(blueprint, difficulty), kFirstLevel,
			kFirstTurn, difficulty, rules);
		logger_.log(LogLevel::kGameInfo, "Начат уровень " + std::to_string(kFirstLevel));
		afterAction();
	}

	// Играет, пока не наступит победа, поражение, выход в меню, запрос сохранения или загрузки
	// либо пока не закончатся команды. После запроса сохранения или загрузки run можно вызвать снова.
	Outcome run(CommandSource& input, GameView& view)
	{
		while (true)
		{
			showScreen(view);
			if (finished_.has_value())
			{
				return *finished_;
			}
			const Command command = input.next();
			if (input.isClosed() && command.type == Command::Type::kNone)
			{
				return Outcome::kQuit;
			}
			const std::optional<Outcome> outcome = handleCommand(command, view);
			if (outcome.has_value())
			{
				return *outcome;
			}
		}
	}

	GameState& getState()
	{
		return *state_;
	}

	const GameState& getState() const
	{
		return *state_;
	}

	std::string getModeName() const
	{
		return levels_.getModeName();
	}

	// Заменяет партию загруженной. Если сохранение не подходит этому режиму, бросает исключение
	// и текущая партия остаётся прежней.
	void restore(std::unique_ptr<GameState> state)
	{
		if (state == nullptr || !levels_.isValidLevel(state->getLevelNumber()))
		{
			throw std::invalid_argument("Saved game does not fit this game mode");
		}
		state_ = std::move(state);
		choice_.reset();
		targetAbility_.reset();
		finished_.reset();
		logger_.log(LogLevel::kGameInfo, "Партия восстановлена: уровень " + std::to_string(state_->getLevelNumber())
			+ ", ход " + std::to_string(state_->getTurn()));
	}

private:
	static constexpr int kFirstLevel = 1;
	static constexpr int kFirstTurn = 1;

	void showScreen(GameView& view)
	{
		Robot& player = state_->getPlayer();
		state_->getLevel().getField().revealAround(player);
		GameScreen screen;
		screen.field = &state_->getLevel().getField();
		screen.player = &player;
		screen.levelNumber = state_->getLevelNumber();
		screen.turn = state_->getTurn();
		screen.enemiesLeft = static_cast<int>(state_->getLevel().getEnemyCount());
		screen.difficultyName = state_->getDifficulty().getName();
		screen.activeRules = state_->getRules().describe();
		screen.messages = &state_->getMessages();
		if (choice_.has_value())
		{
			screen.choice = &*choice_;
		}
		if (targetAbility_.has_value())
		{
			screen.cursor = std::make_pair(player.getX() + cursorOffset_.first, player.getY() + cursorOffset_.second);
		}
		view.show(screen);
	}

	std::optional<Outcome> handleCommand(const Command& command, GameView& view)
	{
		state_->clearMessages();
		if (command.type == Command::Type::kMenu)
		{
			return Outcome::kMenu;
		}
		if (choice_.has_value())
		{
			handleChoiceCommand(command);
		}
		else if (targetAbility_.has_value())
		{
			handleTargetCommand(command);
		}
		else
		{
			return handlePlayCommand(command, view);
		}
		return std::nullopt;
	}

	std::optional<Outcome> handlePlayCommand(const Command& command, GameView& view)
	{
		switch (command.type)
		{
			case Command::Type::kMoveUp:
				turns_.movePlayer(*state_, 0, -1);
				break;
			case Command::Type::kMoveDown:
				turns_.movePlayer(*state_, 0, 1);
				break;
			case Command::Type::kMoveLeft:
				turns_.movePlayer(*state_, -1, 0);
				break;
			case Command::Type::kMoveRight:
				turns_.movePlayer(*state_, 1, 0);
				break;
			case Command::Type::kEndTurn:
				turns_.endTurn(*state_);
				break;
			case Command::Type::kChoose:
				useAbilityNumber(command.index);
				return std::nullopt;
			case Command::Type::kOpenInventory:
				openInventory();
				return std::nullopt;
			case Command::Type::kNextViewMode:
				view.nextViewMode();
				return std::nullopt;
			case Command::Type::kSave:
				return Outcome::kSaveRequested;
			case Command::Type::kLoad:
				return Outcome::kLoadRequested;
			case Command::Type::kNone:
			case Command::Type::kMenu:
			case Command::Type::kConfirm:
			case Command::Type::kCancel:
				return std::nullopt;
		}
		afterAction();
		return std::nullopt;
	}

	void handleChoiceCommand(const Command& command)
	{
		if (command.type == Command::Type::kCancel && choice_->canCancel())
		{
			choice_.reset();
			return;
		}
		if (command.type != Command::Type::kChoose)
		{
			return;
		}
		const std::size_t index = static_cast<std::size_t>(command.index - 1);
		if (index >= choice_->getLabels().size())
		{
			state_->addMessage("Нет такого пункта.");
			return;
		}
		state_->addMessage(choice_->choose(index));
		choice_.reset();
		turns_.finishPlayerAction(*state_);
		afterAction();
	}

	void handleTargetCommand(const Command& command)
	{
		switch (command.type)
		{
			case Command::Type::kMoveUp:
				moveCursor(0, -1);
				break;
			case Command::Type::kMoveDown:
				moveCursor(0, 1);
				break;
			case Command::Type::kMoveLeft:
				moveCursor(-1, 0);
				break;
			case Command::Type::kMoveRight:
				moveCursor(1, 0);
				break;
			case Command::Type::kConfirm:
				useAbilityOnCursor();
				break;
			case Command::Type::kCancel:
				targetAbility_.reset();
				state_->addMessage("Применение способности отменено.");
				break;
			default:
				break;
		}
	}

	void moveCursor(int dx, int dy)
	{
		const Robot& player = state_->getPlayer();
		const int x = player.getX() + cursorOffset_.first + dx;
		const int y = player.getY() + cursorOffset_.second + dy;
		if (state_->getLevel().getField().isInside(x, y))
		{
			cursorOffset_.first += dx;
			cursorOffset_.second += dy;
		}
	}

	void useAbilityOnCursor()
	{
		const Robot& player = state_->getPlayer();
		const std::size_t abilityIndex = *targetAbility_;
		const std::pair<int, int> target(player.getX() + cursorOffset_.first, player.getY() + cursorOffset_.second);
		targetAbility_.reset();
		turns_.useAbility(*state_, abilityIndex, target);
		afterAction();
	}

	void useAbilityNumber(int number)
	{
		const Robot& player = state_->getPlayer();
		if (number < 1 || static_cast<std::size_t>(number) > player.getAbilityCount())
		{
			state_->addMessage("Нет такой способности.");
			logger_.log(LogLevel::kGameError, "Выбрана несуществующая способность " + std::to_string(number));
			return;
		}
		const std::size_t abilityIndex = static_cast<std::size_t>(number - 1);
		if (player.getAbility(abilityIndex)->requiresTarget())
		{
			targetAbility_ = abilityIndex;
			cursorOffset_ = {0, 0};
			state_->addMessage("Выберите цель: двигайте прицел, подтвердите или отмените.");
			return;
		}
		turns_.useAbility(*state_, abilityIndex, std::nullopt);
		afterAction();
	}

	void openInventory()
	{
		Choice inventory = choices_.createInventoryChoice(state_->getPlayer());
		if (inventory.isEmpty())
		{
			state_->addMessage("Инвентарь пуст.");
			return;
		}
		choice_ = std::move(inventory);
	}

	// Проверки после любого действия: поражение, награды за ранг, конец уровня.
	void afterAction()
	{
		if (!state_->getPlayer().isAlive())
		{
			logger_.log(LogLevel::kGameInfo, "Робот игрока уничтожен, игра проиграна");
			finished_ = Outcome::kDefeat;
			return;
		}
		startPendingChoice();
		if (!choice_.has_value() && state_->getLevel().getEnemyCount() == 0)
		{
			completeLevel();
		}
	}

	void startPendingChoice()
	{
		Robot& player = state_->getPlayer();
		if (player.getAbilityCount() == 0)
		{
			choice_ = choices_.createStartingAbilityChoice(player);
			return;
		}
		while (player.takePendingUpgrade())
		{
			logger_.log(LogLevel::kGameInfo, "Повышение ранга игрока до " + std::to_string(player.getLevel()));
			Choice reward = choices_.createRewardChoice(player, state_->getRules());
			if (reward.isEmpty())
			{
				state_->addMessage("Повышение ранга! Доступных наград нет.");
				continue;
			}
			choice_ = std::move(reward);
			return;
		}
	}

	void completeLevel()
	{
		const int number = state_->getLevelNumber();
		logger_.log(LogLevel::kGameInfo, "Уровень " + std::to_string(number) + " пройден");
		if (levels_.isLast(number))
		{
			finished_ = Outcome::kVictory;
			return;
		}
		const int nextNumber = number + 1;
		const LevelBlueprint blueprint = levels_.getBlueprint(nextNumber, random_);
		std::unique_ptr<Level> level = builder_.build(blueprint, state_->getDifficulty());
		state_->getPlayer().startNextLevel(state_->getRules().isKeepStatusesBetweenLevels(),
			blueprint.playerStart.first, blueprint.playerStart.second);
		state_->replaceLevel(std::move(level), nextNumber);
		state_->setAbilityUsedThisTurn(false);
		state_->addMessage("Переход на уровень " + std::to_string(nextNumber) + ".");
		logger_.log(LogLevel::kGameInfo, "Переход на уровень " + std::to_string(nextNumber));
	}

	// random_ и levels_ объявлены раньше всего, что их использует.
	Random& random_;
	Logger& logger_;
	LevelSource levels_;
	AbilityFactory abilityFactory_;
	LevelBuilder builder_;
	TurnManager turns_;
	ChoiceBuilder choices_;
	std::unique_ptr<GameState> state_;
	std::optional<Choice> choice_;
	std::optional<std::size_t> targetAbility_;
	std::pair<int, int> cursorOffset_{0, 0};
	std::optional<Outcome> finished_;
};
