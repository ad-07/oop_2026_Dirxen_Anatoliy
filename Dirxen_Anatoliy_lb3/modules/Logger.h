#pragma once

#include <set>
#include <string>

#include "LogLevel.h"

// Интерфейс журнала событий. Остальные части программы знают только его.
class Logger
{
public:
	virtual ~Logger() = default;

	virtual void log(LogLevel level, const std::string& message) = 0;
	// Какие уровни записывать; пустой набор - не записывать ничего.
	virtual void setEnabledLevels(const std::set<LogLevel>& levels) = 0;
	virtual const std::set<LogLevel>& getEnabledLevels() const = 0;
};
