#pragma once

#include <memory>

#include "Item.h"
#include "StatusBase.h"

// Находка предмета: при наложении кладёт предмет в инвентарь, если он есть (только у игрока), и сразу исчезает.
class ItemPickup : public StatusBase
{
public:
	static constexpr const char* kName = "Находка предмета";

	explicit ItemPickup(std::unique_ptr<Item> item);

	std::string getName() const override;
	std::string getDescription() const override;
	void merge(const Status& other) override;
	void onApply(Robot& target) override;
	bool isFinished() const override;

private:
	std::unique_ptr<Item> item_;
	bool isApplied_ = false;
};
