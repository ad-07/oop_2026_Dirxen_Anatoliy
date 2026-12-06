#include "SingleFilePolicy.h"

std::string SingleFilePolicy::getFileName(LogLevel) const
{
	return "robot_game.log";
}
