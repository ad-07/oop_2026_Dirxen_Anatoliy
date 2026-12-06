#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

// Выбор из нескольких пунктов (начальная способность, награда за ранг, предмет инвентаря).
// Каждый пункт знает, что произойдёт при выборе, поэтому игре не нужно разбирать виды пунктов.
class Choice
{
public:
	Choice(const std::string& title, bool canCancel);

	void add(const std::string& label, const std::function<std::string()>& action);

	const std::string& getTitle() const;
	const std::vector<std::string>& getLabels() const;
	bool canCancel() const;
	bool isEmpty() const;
	// Выполняет пункт с номером index (с нуля) и возвращает сообщение о результате.
	std::string choose(std::size_t index) const;

private:
	std::string title_;
	bool canCancel_;
	std::vector<std::string> labels_;
	std::vector<std::function<std::string()>> actions_;
};
