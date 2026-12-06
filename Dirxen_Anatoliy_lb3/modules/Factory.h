#pragma once

#include <optional>
#include <utility>
#include <vector>

class Field;
class Robot;

class Factory
{
public:
	static constexpr int kSize = 2;

	Factory(int x, int y, int productionPeriod);

	int getX() const;
	int getY() const;
	int getProductionPeriod() const;
	int getTurnsLeft() const;
	// Восстановление из сохранения.
	void restoreTurnsLeft(int turnsLeft);

	std::vector<std::pair<int, int>> occupiedCells() const;
	bool occupies(int cellX, int cellY) const;

	bool advanceTurn();

	std::optional<std::pair<int, int>> findExit(const Field& field) const;
	// strengthPercent - сила робота в процентах от базовой (зависит от сложности).
	Robot* produceRobot(int robotX, int robotY, int strengthPercent = 100);

private:
	int x_;
	int y_;
	int productionPeriod_;
	int turnsLeft_;
};
