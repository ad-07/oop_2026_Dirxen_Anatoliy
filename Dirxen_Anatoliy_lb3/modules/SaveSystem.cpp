#include "SaveSystem.h"

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace
{
	constexpr const char* kFormatMark = "RobotGameSave";
	constexpr int kFormatVersion = 1;
	constexpr int kMaxCount = 100000;
}

SaveSystem::SaveSystem(Random& random, const AbilityFactory& abilityFactory, Logger& logger)
	: random_(random), abilityFactory_(abilityFactory), statusFactory_(random), logger_(logger)
{
}

void SaveSystem::save(const GameState& state, const std::string& modeName, const Random& random,
	const std::string& path)
{
	const std::string temporaryPath = path + ".tmp";
	{
		std::ofstream file(temporaryPath);
		if (!file)
		{
			logger_.log(LogLevel::kProgramError, "Не удалось создать файл сохранения " + path);
			throw std::runtime_error("не удалось создать файл сохранения " + path);
		}
		writeState(file, state, modeName, random);
		file.flush();
		if (!file)
		{
			std::remove(temporaryPath.c_str());
			logger_.log(LogLevel::kProgramError, "Ошибка записи файла сохранения " + path);
			throw std::runtime_error("ошибка записи файла сохранения " + path);
		}
	}
	if (std::rename(temporaryPath.c_str(), path.c_str()) != 0)
	{
		std::remove(temporaryPath.c_str());
		logger_.log(LogLevel::kProgramError, "Не удалось заменить файл сохранения " + path);
		throw std::runtime_error("не удалось заменить файл сохранения " + path);
	}
	logger_.log(LogLevel::kProgramInfo, "Игра сохранена в файл " + path);
}

SaveSystem::LoadedGame SaveSystem::load(const std::string& path, const std::string& modeName)
{
	logger_.log(LogLevel::kProgramInfo, "Попытка загрузки из файла " + path);
	std::ifstream file(path);
	if (!file)
	{
		logger_.log(LogLevel::kProgramError, "Не удалось загрузиться: нет файла " + path);
		throw std::runtime_error("файл сохранения " + path + " не найден");
	}
	try
	{
		LoadedGame loaded = readState(file, modeName);
		logger_.log(LogLevel::kProgramInfo, "Игра загружена из файла " + path);
		return loaded;
	}
	catch (const std::exception& error)
	{
		const std::string reason = std::string("сохранение повреждено или не подходит: ") + error.what();
		logger_.log(LogLevel::kProgramError, "Не удалось загрузиться из " + path + ": " + reason);
		throw std::runtime_error(reason);
	}
}

std::string SaveSystem::readModeName(const std::string& path)
{
	std::ifstream file(path);
	if (!file)
	{
		throw std::runtime_error("файл сохранения " + path + " не найден");
	}
	try
	{
		return readModeName(file);
	}
	catch (const std::exception& error)
	{
		throw std::runtime_error(std::string("сохранение повреждено: ") + error.what());
	}
}

void SaveSystem::writeState(std::ostream& output, const GameState& state, const std::string& modeName,
	const Random& random) const
{
	output << kFormatMark << ' ' << kFormatVersion << '\n';
	output << "mode " << std::quoted(modeName) << '\n';
	output << "level " << state.getLevelNumber() << " turn " << state.getTurn() << " abilityUsed "
		<< state.isAbilityUsedThisTurn() << '\n';
	output << "difficulty " << std::quoted(state.getDifficulty().getName()) << ' '
		<< state.getDifficulty().getEnemyStrengthPercent() << ' ' << state.getDifficulty().getModifierChancePercent() << '\n';
	const RuleSet& rules = state.getRules();
	output << "rules " << rules.isOneAbilityPerTurn() << ' ' << rules.isRandomStatusEachTurn() << ' '
		<< rules.isKeepStatusesBetweenLevels() << ' ' << rules.isNoUpgrades() << '\n';
	output << "random ";
	random.save(output);
	output << '\n';
	writeField(output, state.getLevel());
	writeRobot(output, state.getPlayer());
	output << "enemies " << state.getLevel().getEnemyCount() << '\n';
	for (std::size_t index = 0; index < state.getLevel().getEnemyCount(); ++index)
	{
		writeRobot(output, state.getLevel().getEnemy(index));
	}
}

void SaveSystem::writeField(std::ostream& output, const Level& level) const
{
	const Field& field = level.getField();
	output << "field " << field.getWidth() << ' ' << field.getHeight() << '\n';
	for (int y = 0; y < field.getHeight(); ++y)
	{
		for (int x = 0; x < field.getWidth(); ++x)
		{
			const Cell& cell = field.getCell(x, y);
			output << "cell " << static_cast<int>(cell.getType()) << ' ' << cell.isDiscovered() << ' '
				<< cell.getStatusNames().size();
			for (const std::string& name : cell.getStatusNames())
			{
				output << ' ' << std::quoted(name);
			}
			output << '\n';
		}
	}
	output << "factories " << level.getFactoryCount() << '\n';
	for (std::size_t index = 0; index < level.getFactoryCount(); ++index)
	{
		const Factory& factory = level.getFactory(index);
		output << "factory " << factory.getX() << ' ' << factory.getY() << ' ' << factory.getProductionPeriod() << ' '
			<< factory.getTurnsLeft() << '\n';
	}
}

void SaveSystem::writeRobot(std::ostream& output, const Robot& robot) const
{
	output << "robot " << robot.isEnemy() << ' ' << robot.getX() << ' ' << robot.getY() << ' '
		<< robot.getMaxHealth() << ' ' << robot.getBaseAttack() << ' ' << robot.getMaxPower() << ' '
		<< robot.getXpNextLevel() << ' ' << robot.getSpeed() << ' ' << robot.getVisionRange() << ' '
		<< robot.getHealth() << ' ' << robot.getPower() << ' ' << robot.getXp() << ' ' << robot.getLevel() << ' '
		<< robot.getMovePoints() << ' ' << robot.getPendingUpgradeCount() << '\n';
	output << "abilities " << robot.getAbilityCount() << '\n';
	for (std::size_t index = 0; index < robot.getAbilityCount(); ++index)
	{
		output << std::quoted(robot.getAbility(index)->getName()) << ' ' << robot.getAbility(index)->getUpgradeCount() << '\n';
	}
	output << "statuses " << robot.getStatusCount() << '\n';
	for (std::size_t index = 0; index < robot.getStatusCount(); ++index)
	{
		const Status& status = robot.getStatus(index);
		const std::vector<int> values = status.getState();
		output << std::quoted(status.getName()) << ' ' << values.size();
		for (int value : values)
		{
			output << ' ' << value;
		}
		output << '\n';
	}
	const Inventory* inventory = robot.getInventory();
	const std::size_t itemCount = inventory == nullptr ? 0 : inventory->getItemCount();
	output << "items " << itemCount << '\n';
	for (std::size_t index = 0; index < itemCount; ++index)
	{
		output << std::quoted(inventory->getItem(index).getName()) << '\n';
	}
}

SaveSystem::LoadedGame SaveSystem::readState(std::istream& input, const std::string& modeName)
{
	const std::string savedMode = readModeName(input);
	if (savedMode != modeName)
	{
		throw std::runtime_error("сохранение сделано в другом режиме игры (" + savedMode + ")");
	}
	expectWord(input, "level");
	const int levelNumber = readValue<int>(input, "номер уровня");
	expectWord(input, "turn");
	const int turn = readValue<int>(input, "номер хода");
	expectWord(input, "abilityUsed");
	const bool isAbilityUsed = readValue<bool>(input, "признак способности");
	expectWord(input, "difficulty");
	const std::string difficultyName = readText(input, "название сложности");
	const int strength = readValue<int>(input, "сила врагов");
	const int chance = readValue<int>(input, "вероятность модификаторов");
	expectWord(input, "rules");
	const bool oneAbility = readValue<bool>(input, "правило 1");
	const bool randomStatus = readValue<bool>(input, "правило 2");
	const bool keepStatuses = readValue<bool>(input, "правило 3");
	const bool noUpgrades = readValue<bool>(input, "правило 4");

	expectWord(input, "random");
	std::string randomState;
	std::getline(input, randomState);
	std::istringstream randomCheck(randomState);
	Random probe(0);
	probe.load(randomCheck);

	std::unique_ptr<Level> level = readLevel(input);
	std::unique_ptr<Robot> player = readRobot(input);
	if (player->isEnemy())
	{
		throw std::runtime_error("первым в сохранении должен быть робот игрока");
	}
	expectWord(input, "enemies");
	const int enemyCount = readValue<int>(input, "число врагов");
	if (enemyCount < 0 || enemyCount > kMaxCount)
	{
		throw std::runtime_error("неверное число врагов");
	}
	for (int index = 0; index < enemyCount; ++index)
	{
		std::unique_ptr<Robot> enemy = readRobot(input);
		level->addEnemy(std::move(enemy));
	}
	player->takeEvents();
	LoadedGame loaded;
	loaded.state = std::make_unique<GameState>(std::move(player), std::move(level), levelNumber, turn,
		Difficulty(difficultyName, strength, chance), RuleSet(oneAbility, randomStatus, keepStatuses, noUpgrades));
	loaded.state->setAbilityUsedThisTurn(isAbilityUsed);
	loaded.randomState = randomState;
	return loaded;
}

std::unique_ptr<Level> SaveSystem::readLevel(std::istream& input)
{
	expectWord(input, "field");
	const int width = readValue<int>(input, "ширина поля");
	const int height = readValue<int>(input, "высота поля");
	std::unique_ptr<Level> level = std::make_unique<Level>(width, height, random_);
	readField(input, *level);
	return level;
}

void SaveSystem::readField(std::istream& input, Level& level)
{
	Field& field = level.getField();
	for (int y = 0; y < field.getHeight(); ++y)
	{
		for (int x = 0; x < field.getWidth(); ++x)
		{
			expectWord(input, "cell");
			const int typeNumber = readValue<int>(input, "тип клетки");
			if (typeNumber < static_cast<int>(Cell::Type::kFloor) || typeNumber > static_cast<int>(Cell::Type::kFactory))
			{
				throw std::runtime_error("неизвестный тип клетки");
			}
			Cell::Type type = static_cast<Cell::Type>(typeNumber);
			// Клетки фабрик создаст сама фабрика ниже.
			field.setCellType(x, y, type == Cell::Type::kFactory ? Cell::Type::kFloor : type);
			const bool isDiscovered = readValue<bool>(input, "признак открытия клетки");
			const int statusCount = readValue<int>(input, "число статусов клетки");
			if (statusCount < 0 || statusCount > static_cast<int>(Cell::kMaxStatusCount))
			{
				throw std::runtime_error("неверное число статусов клетки");
			}
			for (int index = 0; index < statusCount; ++index)
			{
				const std::string name = readText(input, "название статуса клетки");
				statusFactory_.createCellStatus(name);
				field.addCellStatus(x, y, name);
			}
			if (isDiscovered)
			{
				field.discoverCell(x, y);
			}
		}
	}
	expectWord(input, "factories");
	const int factoryCount = readValue<int>(input, "число фабрик");
	if (factoryCount < 0 || factoryCount > kMaxCount)
	{
		throw std::runtime_error("неверное число фабрик");
	}
	for (int index = 0; index < factoryCount; ++index)
	{
		expectWord(input, "factory");
		const int x = readValue<int>(input, "x фабрики");
		const int y = readValue<int>(input, "y фабрики");
		const int period = readValue<int>(input, "период фабрики");
		const int turnsLeft = readValue<int>(input, "таймер фабрики");
		Factory factory(x, y, period);
		factory.restoreTurnsLeft(turnsLeft);
		level.addFactory(factory);
	}
}

std::unique_ptr<Robot> SaveSystem::readRobot(std::istream& input)
{
	expectWord(input, "robot");
	const bool isEnemy = readValue<bool>(input, "признак врага");
	const int x = readValue<int>(input, "x робота");
	const int y = readValue<int>(input, "y робота");
	const int maxHealth = readValue<int>(input, "максимальное здоровье");
	const int attack = readValue<int>(input, "атака");
	const int maxPower = readValue<int>(input, "максимальная энергия");
	const int xpNext = readValue<int>(input, "опыт до ранга");
	const int speed = readValue<int>(input, "скорость");
	const int vision = readValue<int>(input, "обзор");
	const int health = readValue<int>(input, "здоровье");
	const int power = readValue<int>(input, "энергия");
	const int xp = readValue<int>(input, "опыт");
	const int level = readValue<int>(input, "ранг");
	const int movePoints = readValue<int>(input, "очки шагов");
	const int pending = readValue<int>(input, "ожидающие повышения");
	if (health < 1 || health > maxHealth || power < 0 || power > maxPower || xp < 0)
	{
		throw std::runtime_error("неверные характеристики робота");
	}
	std::unique_ptr<Robot> robot = std::make_unique<Robot>(maxHealth, attack, maxPower, xpNext, speed, vision, isEnemy, x, y);
	if (xp >= xpNext)
	{
		throw std::runtime_error("опыт не может быть не меньше порога ранга");
	}
	robot->setHealth(health);
	robot->setPower(power);
	robot->setXp(xp);
	robot->restoreProgress(level, movePoints, pending);
	readAbilities(input, *robot);
	readStatuses(input, *robot);
	readItems(input, *robot);
	return robot;
}

void SaveSystem::readAbilities(std::istream& input, Robot& robot)
{
	expectWord(input, "abilities");
	const int count = readValue<int>(input, "число способностей");
	if (count < 0 || count > kMaxCount)
	{
		throw std::runtime_error("неверное число способностей");
	}
	for (int index = 0; index < count; ++index)
	{
		std::unique_ptr<Ability> ability = abilityFactory_.createByName(readText(input, "название способности"));
		const int upgrades = readValue<int>(input, "число улучшений");
		if (upgrades < 0)
		{
			throw std::runtime_error("неверное число улучшений");
		}
		for (int upgrade = 0; upgrade < upgrades; ++upgrade)
		{
			ability->upgrade();
		}
		robot.addAbility(std::move(ability));
	}
}

void SaveSystem::readStatuses(std::istream& input, Robot& robot)
{
	expectWord(input, "statuses");
	const int count = readValue<int>(input, "число статусов");
	if (count < 0 || count > kMaxCount)
	{
		throw std::runtime_error("неверное число статусов");
	}
	for (int index = 0; index < count; ++index)
	{
		std::unique_ptr<Status> status = statusFactory_.createStatus(readText(input, "название статуса"));
		const int valueCount = readValue<int>(input, "число значений статуса");
		if (valueCount < 0 || valueCount > kMaxCount)
		{
			throw std::runtime_error("неверное число значений статуса");
		}
		std::vector<int> values;
		for (int valueIndex = 0; valueIndex < valueCount; ++valueIndex)
		{
			values.push_back(readValue<int>(input, "значение статуса"));
		}
		status->setState(values);
		robot.addStatus(std::move(status));
	}
}

void SaveSystem::readItems(std::istream& input, Robot& robot)
{
	expectWord(input, "items");
	const int count = readValue<int>(input, "число предметов");
	if (count < 0 || count > kMaxCount || (count > 0 && robot.getInventory() == nullptr))
	{
		throw std::runtime_error("неверное число предметов");
	}
	for (int index = 0; index < count; ++index)
	{
		robot.getInventory()->addItem(statusFactory_.createItem(readText(input, "название предмета")));
	}
}

std::string SaveSystem::readModeName(std::istream& input) const
{
	expectWord(input, kFormatMark);
	if (readValue<int>(input, "версия формата") != kFormatVersion)
	{
		throw std::runtime_error("неизвестная версия формата сохранения");
	}
	expectWord(input, "mode");
	return readText(input, "режим игры");
}

template <typename Value>
Value SaveSystem::readValue(std::istream& input, const std::string& what) const
{
	Value value;
	if (!(input >> value))
	{
		throw std::runtime_error("не удалось прочитать: " + what);
	}
	return value;
}

std::string SaveSystem::readText(std::istream& input, const std::string& what) const
{
	std::string text;
	if (!(input >> std::quoted(text)))
	{
		throw std::runtime_error("не удалось прочитать: " + what);
	}
	return text;
}

void SaveSystem::expectWord(std::istream& input, const std::string& word) const
{
	std::string actual;
	if (!(input >> actual) || actual != word)
	{
		throw std::runtime_error("ожидалось слово " + word);
	}
}
