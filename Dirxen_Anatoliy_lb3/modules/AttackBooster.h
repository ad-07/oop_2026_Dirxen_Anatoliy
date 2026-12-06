#pragma once

#include "Item.h"

class AttackBooster : public Item
{
public:
	std::string getName() const override;
	void use(Robot& user) override;
};
