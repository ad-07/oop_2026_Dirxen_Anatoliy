#pragma once

#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "Ability.h"
#include "Random.h"

// Создаёт способности. Виды способностей регистрируются в конструкторе, поэтому
// новая способность добавляется одной строкой и не требует правки остального кода.
class AbilityFactory
{
public:
	explicit AbilityFactory(Random& random);

	std::size_t getCount() const;
	std::string getName(std::size_t index) const;
	std::unique_ptr<Ability> create(std::size_t index) const;
	// Для загрузки сохранения; бросает исключение, если способности с таким именем нет.
	std::unique_ptr<Ability> createByName(const std::string& name) const;
	// Вражеские роботы получают случайную способность из тех, что умеют использовать враги.
	std::unique_ptr<Ability> createRandomEnemyAbility() const;

private:
	template <typename AbilityType>
	void registerAbility();

	Random& random_;
	std::vector<std::string> names_;
	std::vector<std::function<std::unique_ptr<Ability>()>> creators_;
	std::vector<std::size_t> enemyIndices_;
};
