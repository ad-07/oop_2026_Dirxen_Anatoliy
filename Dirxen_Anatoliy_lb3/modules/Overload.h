#pragma once

#include "StatusBase.h"

// Перегрузка: блокирует одно применение способности и исчезает. Повторные наложения считаются одной перегрузкой.
class Overload : public StatusBase
{
public:
	static constexpr const char* kName = "Перегрузка";

	std::string getName() const override;
	std::string getDescription() const override;
	void merge(const Status& other) override;
	bool tryBlockAbility() override;
	bool isFinished() const override;

private:
	bool isUsed_ = false;
};
