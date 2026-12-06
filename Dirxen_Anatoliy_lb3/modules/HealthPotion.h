#pragma once

#include "Item.h"

class HealthPotion : public Item
{
public:
	std::string getName() const override;
	void use(Robot& user) override;
};
