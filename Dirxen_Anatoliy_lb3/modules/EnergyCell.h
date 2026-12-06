#pragma once

#include "Item.h"

class EnergyCell : public Item
{
public:
	std::string getName() const override;
	void use(Robot& user) override;
};
