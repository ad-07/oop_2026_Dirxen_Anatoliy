#pragma once

#include <string>

#include "LogLevel.h"

// Политика файлов журнала: все записи в одном файле.
class SingleFilePolicy
{
public:
	std::string getFileName(LogLevel level) const;
};
