#pragma once

#include <string>
#include <vector>

#include "Cell.h"
#include "Random.h"
#include "StatusFactory.h"

class Robot;

class Field
{
public:
	static constexpr int kMinSize = 5;
	static constexpr int kMaxSize = 50;
	// Вероятности (в процентах) числа статусов на клетке по умолчанию: 0 статусов, 1 статус; остальное - 2.
	static constexpr int kDefaultNoStatusPercent = 70;
	static constexpr int kDefaultOneStatusPercent = 22;

	Field(int width, int height, Random& random);

	int getWidth() const;
	int getHeight() const;

	bool isInside(int x, int y) const;
	bool isWalkable(int x, int y) const;
	bool isFree(int x, int y) const;

	const Cell& getCell(int x, int y) const;
	Robot* getRobot(int x, int y) const;
	// Все роботы (включая центральный) в квадрате с заданным радиусом вокруг клетки.
	std::vector<Robot*> getRobotsInRadius(int centerX, int centerY, int radius) const;
	void setCellType(int x, int y, Cell::Type type);

	void addRobot(Robot& robot);
	void removeRobot(const Robot& robot);
	bool moveRobot(Robot& robot, int newX, int newY);

	void revealAround(const Robot& observer);
	// Помечает клетку открытой (нужно при загрузке сохранения).
	void discoverCell(int x, int y);

	// Добавляет клетке статус, который она будет накладывать (не больше двух на клетку).
	void addCellStatus(int x, int y, const std::string& statusName);
	// Случайно раздаёт проходимым клеткам от 0 до 2 статусов. Вызывается отдельно от конструктора.
	void generateCellStatuses(int noStatusPercent = kDefaultNoStatusPercent,
		int oneStatusPercent = kDefaultOneStatusPercent);
	// Накладывает на робота все статусы его клетки, затем убирает у клетки один случайный.
	void applyCellStatuses(Robot& robot);

private:
	void generateTerrain();
	int rollCellStatusCount(int noStatusPercent, int oneStatusPercent);
	Cell& cellAt(int x, int y);
	int indexOf(int x, int y) const;

	int width_;
	int height_;
	Random& random_;
	StatusFactory statusFactory_;
	std::vector<Cell> cells_;
};
