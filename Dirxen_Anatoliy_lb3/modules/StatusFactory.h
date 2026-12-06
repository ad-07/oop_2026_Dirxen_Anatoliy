#pragma once

#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "Item.h"
#include "Random.h"
#include "Status.h"

// Создаёт статусы и предметы. Виды регистрируются в конструкторе: новый статус или предмет
// добавляется одной строкой. Создание по названию нужно полю (статусы клеток) и загрузке сохранения.
class StatusFactory
{
public:
	explicit StatusFactory(Random& random);

	std::string chooseRandomCellStatusName();
	// Бросает исключение, если клетка не может накладывать статус с таким названием.
	std::unique_ptr<Status> createCellStatus(const std::string& name);

	// Статус с начальными значениями; нужен загрузке, которая затем восстанавливает его состояние.
	std::unique_ptr<Status> createStatus(const std::string& name);
	std::unique_ptr<Item> createItem(const std::string& name);

private:
	std::unique_ptr<Item> createRandomItem();

	Random& random_;
	std::vector<std::string> statusNames_;
	std::vector<std::function<std::unique_ptr<Status>()>> statusCreators_;
	// Индексы статусов, которые могут накладывать клетки.
	std::vector<std::size_t> cellStatusIndices_;
	std::vector<std::function<std::unique_ptr<Item>()>> itemCreators_;
};
