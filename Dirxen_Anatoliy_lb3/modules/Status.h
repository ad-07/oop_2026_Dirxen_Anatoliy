#pragma once

#include <string>
#include <vector>

class Robot;

class Status
{
public:
	virtual ~Status() = default;

	// Название вида статуса. Виды не перечисляются в enum: новый статус - новый класс и регистрация в StatusFactory.
	virtual std::string getName() const = 0;
	virtual std::string getDescription() const = 0;
	// Объединение со вторым статусом того же типа (правило накопления у каждого статуса своё).
	virtual void merge(const Status& other) = 0;
	// Мгновенный эффект в момент наложения.
	virtual void onApply(Robot& target) = 0;
	// Конец хода владельца. Возвращает урон, который нужно нанести владельцу.
	virtual int advanceTurn() = 0;
	virtual bool blocksMovement() const = 0;
	// Если статус запрещает способность, возвращает true (и может погаснуть).
	virtual bool tryBlockAbility() = 0;
	// Принимает входящий урон, возвращает ту часть, которая прошла дальше.
	virtual int absorbDamage(int damage) = 0;
	virtual int modifyAttack(int attack) const = 0;
	virtual bool isFinished() const = 0;
	// Числовое состояние для сохранения (оставшиеся ходы, мощность и т. д.).
	virtual std::vector<int> getState() const = 0;
	// Восстанавливает состояние из сохранения; бросает исключение, если данные неверны.
	virtual void setState(const std::vector<int>& state) = 0;
};
