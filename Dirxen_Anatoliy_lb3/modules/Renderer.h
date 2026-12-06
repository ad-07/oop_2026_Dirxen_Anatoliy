#pragma once

#include <ostream>
#include <string>
#include <vector>

#include "Cell.h"
#include "ControlConfig.h"
#include "GameScreen.h"
#include "GameView.h"

class Field;
class Robot;

// Визуализация в консоли. Знает только описание экрана и настройки управления (для подсказок);
// ввода не читает.
class Renderer : public GameView
{
public:
	enum class ViewMode
	{
		kStandard,
		kHighlightEnemies,
		kHighlightObstacles,
		kHighlightStatusCells
	};

	Renderer(std::ostream& output, const ControlConfig& config);

	void show(const GameScreen& screen) override;
	void nextViewMode() override;
	ViewMode getViewMode() const;

	// Меню программы (главное меню, выбор режима, сложности и т. д.).
	void showMenu(const std::string& title, const std::vector<std::string>& items) const;
	void showText(const std::string& text) const;
	void showGameOver(bool victory) const;

private:
	void renderField(const GameScreen& screen) const;
	void renderStats(const GameScreen& screen) const;
	void renderAbilities(const Robot& player) const;
	void renderMessages(const std::vector<std::string>& messages) const;
	void renderChoice(const Choice& choice) const;
	void renderHints(const GameScreen& screen) const;
	std::string cellText(const GameScreen& screen, int x, int y) const;
	std::string highlightColor(const Field& field, const Robot& player, int x, int y) const;
	char symbolAt(const Field& field, const Robot& player, int x, int y) const;
	char terrainSymbol(Cell::Type type) const;
	std::string describeViewMode() const;
	std::string key(Command::Type type) const;

	std::ostream& output_;
	const ControlConfig& config_;
	ViewMode viewMode_;
};
