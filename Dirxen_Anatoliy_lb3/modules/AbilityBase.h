#pragma once

#include "Ability.h"

// Общая часть всех способностей: счётчик улучшений и описание. Здесь только то, что нужно каждой способности.
class AbilityBase : public Ability
{
public:
	bool canUpgrade() const override;
	void upgrade() override;
	int getUpgradeCount() const override;
	std::string getDescription() const override;

protected:
	// Конкретное изменение характеристик при улучшении.
	virtual void applyUpgrade() = 0;

private:
	static constexpr int kMaxUpgradeCount = 3;

	int upgradeCount_ = 0;
};
