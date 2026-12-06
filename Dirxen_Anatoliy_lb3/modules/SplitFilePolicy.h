#pragma once

#include <string>

#include "LogLevel.h"

// Политика файлов журнала: информация и ошибки пишутся в разные файлы.
class SplitFilePolicy
{
public:
	std::string getFileName(LogLevel level) const;
};
