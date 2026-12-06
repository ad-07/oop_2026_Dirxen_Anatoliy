#pragma once

#include <string>

class AbilityContext;

// Интерфейс способности: ничего не хранит, только публичные чисто виртуальные методы.
// Виды способностей не перечисляются в enum: новая способность - это новый класс и одна строка в AbilityFactory.
class Ability
{
public:
	virtual ~Ability() = default;

	// Возвращает false, если применить способность не удалось (энергия при этом не тратится).
	virtual bool use(AbilityContext& context) = 0;
	virtual int getCost() const = 0;
	virtual std::string getName() const = 0;
	virtual std::string getDescription() const = 0;
	// Нужна ли способности цель, которую выбирает игрок.
	virtual bool requiresTarget() const = 0;
	virtual bool canUpgrade() const = 0;
	virtual void upgrade() = 0;
	virtual int getUpgradeCount() const = 0;
	virtual std::string getUpgradeDescription() const = 0;
};
