#pragma once

#include <fstream>
#include <map>
#include <set>
#include <string>

#include "Logger.h"

// Журнал в файлах. Параметр шаблона - политика, которая решает, в какой файл попадает запись:
// SingleFilePolicy (всё в одном файле) или SplitFilePolicy (информация и ошибки отдельно).
// Файл создаётся при первой записи, поэтому без включённых уровней файлов нет.
template <typename FilePolicy>
class FileLogger : public Logger
{
public:
	explicit FileLogger(const std::set<LogLevel>& enabledLevels = {LogLevel::kProgramInfo, LogLevel::kGameInfo,
		LogLevel::kProgramError, LogLevel::kGameError})
		: enabledLevels_(enabledLevels)
	{
	}

	void log(LogLevel level, const std::string& message) override
	{
		if (enabledLevels_.count(level) == 0)
		{
			return;
		}
		const std::string fileName = policy_.getFileName(level);
		std::ofstream& file = files_[fileName];
		if (!file.is_open())
		{
			file.open(fileName, std::ios::app);
		}
		file << '[' << getTag(level) << "] " << message << std::endl;
	}

	void setEnabledLevels(const std::set<LogLevel>& levels) override
	{
		enabledLevels_ = levels;
	}

	const std::set<LogLevel>& getEnabledLevels() const override
	{
		return enabledLevels_;
	}

private:
	std::string getTag(LogLevel level) const
	{
		switch (level)
		{
			case LogLevel::kProgramInfo:
				return "PROGRAM";
			case LogLevel::kGameInfo:
				return "GAME";
			case LogLevel::kProgramError:
				return "PROGRAM ERROR";
			case LogLevel::kGameError:
				return "GAME ERROR";
		}
		return "?";
	}

	FilePolicy policy_;
	std::set<LogLevel> enabledLevels_;
	std::map<std::string, std::ofstream> files_;
};
