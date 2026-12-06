#include <exception>
#include <iostream>
#include <random>

#include "modules/Application.h"
#include "modules/FileLogger.h"
#include "modules/SingleFilePolicy.h"
#include "modules/SplitFilePolicy.h"

int main()
{
	try
	{
		Random random(std::random_device{}());
		// Параметр шаблона выбирает один файл журнала (SingleFilePolicy) или раздельные файлы (SplitFilePolicy).
		FileLogger<SplitFilePolicy> logger({});
		Application application(std::cin, std::cout, random, logger);
		application.run();
	}
	catch (const std::exception& error)
	{
		std::cerr << "Ошибка: " << error.what() << '\n';
		return 1;
	}
	return 0;
}
