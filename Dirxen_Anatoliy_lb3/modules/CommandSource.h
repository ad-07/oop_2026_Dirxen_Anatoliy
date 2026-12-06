#pragma once

#include "Command.h"

// Источник команд для игры. Игра знает только этот интерфейс и не читает ввод сама.
class CommandSource
{
public:
	virtual ~CommandSource() = default;

	// Следующая команда; kNone, если нажата неизвестная клавиша или ввод закончился.
	virtual Command next() = 0;
	// true, когда команд больше не будет (например, конец файла).
	virtual bool isClosed() const = 0;
};
