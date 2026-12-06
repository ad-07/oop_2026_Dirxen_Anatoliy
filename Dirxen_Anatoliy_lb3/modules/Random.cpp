#include "Random.h"

#include <stdexcept>
#include <string>

Random::Random(unsigned int seed)
	: engine_(seed)
{
}

int Random::nextInt(int minimum, int maximum)
{
	if (minimum > maximum)
	{
		throw std::invalid_argument("Invalid random range");
	}
	std::uniform_int_distribution<int> distribution(minimum, maximum);
	return distribution(engine_);
}

std::size_t Random::nextIndex(std::size_t size)
{
	if (size == 0)
	{
		throw std::invalid_argument("Cannot choose from an empty range");
	}
	std::uniform_int_distribution<std::size_t> distribution(0, size - 1);
	return distribution(engine_);
}

void Random::save(std::ostream& output) const
{
	output << engine_;
}

void Random::load(std::istream& input)
{
	std::mt19937 loadedEngine;
	if (!(input >> loadedEngine))
	{
		throw std::runtime_error("Invalid random generator state");
	}
	engine_ = loadedEngine;
}
