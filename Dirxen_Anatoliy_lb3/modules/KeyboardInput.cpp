#include "KeyboardInput.h"

#include <cctype>

KeyboardInput::KeyboardInput(std::istream& input, const ControlConfig& config)
	: input_(input), config_(config)
{
}

Command KeyboardInput::next()
{
	char key = 0;
	while (input_.get(key))
	{
		if (!std::isspace(static_cast<unsigned char>(key)))
		{
			// Если за клавишей сразу идёт конец строки, он относится к этой клавише (после неё ввод может
			// продолжиться запросом имени файла).
			if (input_.peek() == '\n')
			{
				input_.get();
			}
			return config_.getCommand(key);
		}
	}
	return Command{};
}

bool KeyboardInput::isClosed() const
{
	return input_.eof();
}
