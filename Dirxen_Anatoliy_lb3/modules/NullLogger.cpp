#include "NullLogger.h"

void NullLogger::log(LogLevel, const std::string&)
{
}

void NullLogger::setEnabledLevels(const std::set<LogLevel>& levels)
{
	levels_ = levels;
}

const std::set<LogLevel>& NullLogger::getEnabledLevels() const
{
	return levels_;
}
