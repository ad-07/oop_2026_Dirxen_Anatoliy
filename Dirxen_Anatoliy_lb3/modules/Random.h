#pragma once

#include <cstddef>
#include <istream>
#include <ostream>
#include <random>

class Random
{
public:
	explicit Random(unsigned int seed);

	// Случайное число от minimum до maximum включительно.
	int nextInt(int minimum, int maximum);
	// Случайный индекс от 0 до size - 1.
	std::size_t nextIndex(std::size_t size);

	// Состояние генератора для сохранения игры; после загрузки последовательность продолжается.
	void save(std::ostream& output) const;
	// Бросает исключение, если состояние не удалось прочитать (генератор при этом не меняется).
	void load(std::istream& input);

private:
	std::mt19937 engine_;
};
