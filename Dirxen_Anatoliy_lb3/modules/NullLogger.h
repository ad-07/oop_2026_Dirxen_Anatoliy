#pragma once

#include "Logger.h"

// Журнал, который ничего не записывает (для тестов и режима без логирования).
class NullLogger : public Logger
{
public:
	void log(LogLevel level, const std::string& message) override;
	void setEnabledLevels(const std::set<LogLevel>& levels) override;
	const std::set<LogLevel>& getEnabledLevels() const override;

private:
	std::set<LogLevel> levels_;
};
