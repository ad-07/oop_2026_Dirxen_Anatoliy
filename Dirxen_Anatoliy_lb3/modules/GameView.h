#pragma once

#include "GameScreen.h"

// Интерфейс визуализации. Игра передаёт ему описание экрана и не знает, как оно будет нарисовано.
class GameView
{
public:
	virtual ~GameView() = default;

	virtual void show(const GameScreen& screen) = 0;
	// Переключение режима отображения (подсветка врагов, препятствий и т. д.).
	virtual void nextViewMode() = 0;
};
