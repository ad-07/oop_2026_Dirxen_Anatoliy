#pragma once

#include <istream>

#include "CommandSource.h"
#include "ControlConfig.h"

// Читает нажатия клавиш из потока и превращает их в команды по настройкам управления.
// Ничего не знает ни об игре, ни о выводе на экран.
class KeyboardInput : public CommandSource
{
public:
	KeyboardInput(std::istream& input, const ControlConfig& config);

	Command next() override;
	bool isClosed() const override;

private:
	std::istream& input_;
	const ControlConfig& config_;
};
