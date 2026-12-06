#include "SplitFilePolicy.h"

std::string SplitFilePolicy::getFileName(LogLevel level) const
{
	const bool isError = level == LogLevel::kProgramError || level == LogLevel::kGameError;
	return isError ? "robot_game_errors.log" : "robot_game_info.log";
}
