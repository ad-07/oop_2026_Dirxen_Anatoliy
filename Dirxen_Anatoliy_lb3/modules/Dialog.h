#pragma once

#include <istream>
#include <optional>
#include <string>
#include <vector>

#include "Renderer.h"

// Диалог с пользователем вне игрового цикла: выбор пункта меню и ввод текста.
// Игра о нём не знает; им пользуются приложение и сеанс игры.
class Dialog
{
public:
	Dialog(std::istream& input, Renderer& renderer);

	// Номер выбранного пункта с нуля; пусто, если ввод закончился.
	std::optional<std::size_t> askChoice(const std::string& title, const std::vector<std::string>& items);
	// Пустая строка заменяется значением по умолчанию; пусто, если ввод закончился.
	std::optional<std::string> askText(const std::string& prompt, const std::string& defaultValue);
	void showText(const std::string& text) const;
	void showGameOver(bool victory) const;

private:
	std::istream& input_;
	Renderer& renderer_;
};
