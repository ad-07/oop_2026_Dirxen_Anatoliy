#include "Renderer.h"

#include "Field.h"
#include "Robot.h"

namespace
{
	constexpr char kPlayerSymbol = '@';
	constexpr char kEnemySymbol = 'E';
	constexpr char kAllySymbol = 'A';
	constexpr char kUnknownSymbol = '?';
	constexpr char kFloorSymbol = '.';
	constexpr char kSwampSymbol = '~';
	constexpr char kWallSymbol = '#';
	constexpr char kFactorySymbol = 'F';

	constexpr const char* kEnemyColor = "\033[31m";
	constexpr const char* kObstacleColor = "\033[90m";
	constexpr const char* kStatusCellColor = "\033[33m";
	constexpr const char* kCursorColor = "\033[7m";
	constexpr const char* kResetColor = "\033[0m";
}

Renderer::Renderer(std::ostream& output, const ControlConfig& config)
	: output_(output), config_(config), viewMode_(ViewMode::kStandard)
{
}

void Renderer::show(const GameScreen& screen)
{
	output_ << "\n";
	renderField(screen);
	renderStats(screen);
	renderAbilities(*screen.player);
	renderMessages(*screen.messages);
	if (screen.choice != nullptr)
	{
		renderChoice(*screen.choice);
	}
	else
	{
		renderHints(screen);
	}
	output_ << "> " << std::flush;
}

void Renderer::showMenu(const std::string& title, const std::vector<std::string>& items) const
{
	output_ << "\n" << title << "\n";
	for (std::size_t index = 0; index < items.size(); ++index)
	{
		output_ << (index + 1) << ") " << items[index] << "\n";
	}
	output_ << "Выберите пункт цифрой.\n> " << std::flush;
}

void Renderer::showText(const std::string& text) const
{
	output_ << "\n" << text << "\n";
}

void Renderer::showGameOver(bool victory) const
{
	output_ << "\n" << (victory ? "ПОБЕДА! Все уровни пройдены." : "ПОРАЖЕНИЕ. Ваш робот уничтожен.") << "\n";
}

void Renderer::nextViewMode()
{
	switch (viewMode_)
	{
		case ViewMode::kStandard:
			viewMode_ = ViewMode::kHighlightEnemies;
			break;
		case ViewMode::kHighlightEnemies:
			viewMode_ = ViewMode::kHighlightObstacles;
			break;
		case ViewMode::kHighlightObstacles:
			viewMode_ = ViewMode::kHighlightStatusCells;
			break;
		case ViewMode::kHighlightStatusCells:
			viewMode_ = ViewMode::kStandard;
			break;
	}
}

Renderer::ViewMode Renderer::getViewMode() const
{
	return viewMode_;
}

void Renderer::renderField(const GameScreen& screen) const
{
	for (int y = 0; y < screen.field->getHeight(); ++y)
	{
		for (int x = 0; x < screen.field->getWidth(); ++x)
		{
			output_ << cellText(screen, x, y) << ' ';
		}
		output_ << "\n";
	}
}

void Renderer::renderStats(const GameScreen& screen) const
{
	const Robot& player = *screen.player;
	output_ << "Уровень " << screen.levelNumber << " | Ход " << screen.turn << " | Сложность " << screen.difficultyName
		<< " | Врагов осталось " << screen.enemiesLeft << "\n"
		<< "Ранг " << player.getLevel()
		<< " | Здоровье " << player.getHealth() << "/" << player.getMaxHealth()
		<< " | Энергия " << player.getPower() << "/" << player.getMaxPower()
		<< " | Опыт " << player.getXp() << "/" << player.getXpNextLevel() << "\n"
		<< "Атака " << player.getAttack()
		<< " | Очки шагов " << player.getMovePoints() << "/" << player.getSpeed()
		<< " | Обзор " << player.getVisionRange()
		<< " | Предметов " << player.getInventory()->getItemCount() << "\n";

	output_ << "Статусы:";
	if (player.getStatusCount() == 0)
	{
		output_ << " нет";
	}
	for (std::size_t index = 0; index < player.getStatusCount(); ++index)
	{
		output_ << " [" << player.getStatus(index).getDescription() << "]";
	}
	output_ << "\n";
	for (const std::string& rule : screen.activeRules)
	{
		output_ << "Правило: " << rule << "\n";
	}
}

void Renderer::renderAbilities(const Robot& player) const
{
	output_ << "Способности:";
	for (std::size_t index = 0; index < player.getAbilityCount(); ++index)
	{
		output_ << " " << (index + 1) << ") " << player.getAbility(index)->getDescription();
	}
	output_ << "\n";
}

void Renderer::renderMessages(const std::vector<std::string>& messages) const
{
	if (messages.empty())
	{
		output_ << "Следующий ход.\n";
		return;
	}
	for (const std::string& message : messages)
	{
		output_ << message << "\n";
	}
}

std::string Renderer::cellText(const GameScreen& screen, int x, int y) const
{
	const std::string symbol(1, symbolAt(*screen.field, *screen.player, x, y));
	if (screen.cursor.has_value() && screen.cursor->first == x && screen.cursor->second == y)
	{
		return kCursorColor + symbol + kResetColor;
	}
	const std::string color = highlightColor(*screen.field, *screen.player, x, y);
	return color.empty() ? symbol : color + symbol + kResetColor;
}

std::string Renderer::highlightColor(const Field& field, const Robot& player, int x, int y) const
{
	const Cell& cell = field.getCell(x, y);
	const bool isVisible = player.canSee(x, y);
	switch (viewMode_)
	{
		case ViewMode::kStandard:
			break;
		case ViewMode::kHighlightEnemies:
			if (isVisible && cell.getRobot() != nullptr && cell.getRobot()->isEnemy())
			{
				return kEnemyColor;
			}
			break;
		case ViewMode::kHighlightObstacles:
			if ((isVisible || cell.isDiscovered()) && !cell.isWalkable())
			{
				return kObstacleColor;
			}
			break;
		case ViewMode::kHighlightStatusCells:
			if (isVisible && cell.hasStatuses())
			{
				return kStatusCellColor;
			}
			break;
	}
	return "";
}

char Renderer::symbolAt(const Field& field, const Robot& player, int x, int y) const
{
	const Cell& cell = field.getCell(x, y);
	if (!player.canSee(x, y))
	{
		return cell.isDiscovered() ? terrainSymbol(cell.getType()) : kUnknownSymbol;
	}

	const Robot* robot = cell.getRobot();
	if (robot == &player)
	{
		return kPlayerSymbol;
	}
	if (robot != nullptr)
	{
		return robot->isEnemy() ? kEnemySymbol : kAllySymbol;
	}
	return terrainSymbol(cell.getType());
}

char Renderer::terrainSymbol(Cell::Type type) const
{
	switch (type)
	{
		case Cell::Type::kSwamp:
			return kSwampSymbol;
		case Cell::Type::kWall:
			return kWallSymbol;
		case Cell::Type::kFactory:
			return kFactorySymbol;
		case Cell::Type::kFloor:
			return kFloorSymbol;
	}
	return kFloorSymbol;
}

std::string Renderer::describeViewMode() const
{
	switch (viewMode_)
	{
		case ViewMode::kStandard:
			return "обычный";
		case ViewMode::kHighlightEnemies:
			return "подсветка врагов";
		case ViewMode::kHighlightObstacles:
			return "подсветка препятствий";
		case ViewMode::kHighlightStatusCells:
			return "подсветка клеток со статусами";
	}
	return "";
}

void Renderer::renderChoice(const Choice& choice) const
{
	output_ << choice.getTitle() << "\n";
	for (std::size_t index = 0; index < choice.getLabels().size(); ++index)
	{
		output_ << (index + 1) << ") " << choice.getLabels()[index] << "\n";
	}
	if (choice.canCancel())
	{
		output_ << key(Command::Type::kCancel) << " - отмена\n";
	}
}

void Renderer::renderHints(const GameScreen& screen) const
{
	if (screen.cursor.has_value())
	{
		output_ << "Прицел: " << key(Command::Type::kMoveUp) << "/" << key(Command::Type::kMoveLeft) << "/"
			<< key(Command::Type::kMoveDown) << "/" << key(Command::Type::kMoveRight) << " - двигать, "
			<< key(Command::Type::kConfirm) << " - подтвердить, " << key(Command::Type::kCancel) << " - отмена\n";
		return;
	}
	output_ << "Команды: " << key(Command::Type::kMoveUp) << "/" << key(Command::Type::kMoveLeft) << "/"
		<< key(Command::Type::kMoveDown) << "/" << key(Command::Type::kMoveRight) << " - шаг или атака, "
		<< config_.getKey(Command{Command::Type::kChoose, 1}) << "-" << config_.getKey(Command{Command::Type::kChoose, ControlConfig::kMaxChoice})
		<< " - способность, " << key(Command::Type::kOpenInventory) << " - инвентарь, "
		<< key(Command::Type::kNextViewMode) << " - режим (" << describeViewMode() << "), "
		<< key(Command::Type::kEndTurn) << " - закончить ход, " << key(Command::Type::kSave) << " - сохранить, "
		<< key(Command::Type::kLoad) << " - загрузить, " << key(Command::Type::kMenu) << " - меню\n";
}

std::string Renderer::key(Command::Type type) const
{
	return std::string(1, config_.getKey(Command{type, 0}));
}
