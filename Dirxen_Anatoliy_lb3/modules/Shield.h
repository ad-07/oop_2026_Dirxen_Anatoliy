#pragma once

#include "StatusBase.h"

// Щит: поглощает фиксированное количество урона. Несколько щитов складываются.
class Shield : public StatusBase
{
public:
	static constexpr const char* kName = "Щит";

	explicit Shield(int absorbCapacity);

	std::string getName() const override;
	std::string getDescription() const override;
	void merge(const Status& other) override;
	int absorbDamage(int damage) override;
	bool isFinished() const override;
	std::vector<int> getState() const override;
	void setState(const std::vector<int>& state) override;

private:
	int remainingCapacity_;
};
