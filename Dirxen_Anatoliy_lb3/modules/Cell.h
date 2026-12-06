#pragma once

#include <cstddef>
#include <string>
#include <vector>

class Robot;

class Cell
{
public:
	static constexpr std::size_t kMaxStatusCount = 2;

	enum class Type
	{
		kFloor,
		kSwamp,
		kWall,
		kFactory
	};

	explicit Cell(Type type);

	Type getType() const;
	void setType(Type type);

	bool isWalkable() const;
	int getMoveCost() const;

	Robot* getRobot() const;
	void setRobot(Robot* robot);

	bool isDiscovered() const;
	void discover();

	// Названия статусов, которые клетка накладывает на наступившего робота (создаёт их StatusFactory).
	const std::vector<std::string>& getStatusNames() const;
	bool hasStatuses() const;
	void addStatusName(const std::string& name);
	void removeStatusNameAt(std::size_t index);

private:
	Type type_;
	Robot* robot_;
	bool discovered_;
	std::vector<std::string> statusNames_;
};
