#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "Status.h"

class Robot;

// Набор статусов одного робота: накопление, обработка урона, хода и запретов.
class StatusSet
{
public:
	// Возвращает true, если статус остался у робота (сохранён или объединён с таким же).
	bool add(std::unique_ptr<Status> status, Robot& owner);

	// Конец хода: возвращает суммарный периодический урон.
	int advanceTurn();
	bool isMovementBlocked() const;
	bool tryBlockAbility();
	int absorbDamage(int damage);
	int modifyAttack(int attack) const;

	void clear();
	std::size_t getCount() const;
	const Status& get(std::size_t index) const;

private:
	void removeFinished();

	std::vector<std::unique_ptr<Status>> statuses_;
};
