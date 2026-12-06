#include "Dialog.h"

#include <exception>

Dialog::Dialog(std::istream& input, Renderer& renderer)
	: input_(input), renderer_(renderer)
{
}

std::optional<std::size_t> Dialog::askChoice(const std::string& title, const std::vector<std::string>& items)
{
	while (true)
	{
		renderer_.showMenu(title, items);
		std::string line;
		if (!std::getline(input_, line))
		{
			return std::nullopt;
		}
		try
		{
			const int number = std::stoi(line);
			if (number >= 1 && static_cast<std::size_t>(number) <= items.size())
			{
				return static_cast<std::size_t>(number - 1);
			}
		}
		catch (const std::exception&)
		{
			// Не число: просим ввести снова.
		}
		renderer_.showText("Введите номер пункта из списка.");
	}
}

std::optional<std::string> Dialog::askText(const std::string& prompt, const std::string& defaultValue)
{
	renderer_.showText(prompt + " [" + defaultValue + "]:");
	std::string line;
	if (!std::getline(input_, line))
	{
		return std::nullopt;
	}
	return line.empty() ? defaultValue : line;
}

void Dialog::showText(const std::string& text) const
{
	renderer_.showText(text);
}

void Dialog::showGameOver(bool victory) const
{
	renderer_.showGameOver(victory);
}
