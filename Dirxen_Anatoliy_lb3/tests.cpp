// Демонстрационные проверки классов. Запуск: make test
#include <iostream>
#include <memory>
#include <optional>
#include <iterator>
#include <vector>
#include <sstream>
#include <stdexcept>
#include <cstdio>
#include <fstream>

#include "modules/Application.h"
#include "modules/ControlConfig.h"
#include "modules/Difficulty.h"
#include "modules/FileLogger.h"
#include "modules/FixedLevels.h"
#include "modules/Game.h"
#include "modules/InfiniteLevels.h"
#include "modules/KeyboardInput.h"
#include "modules/NullLogger.h"
#include "modules/RandomLevelGenerator.h"
#include "modules/RandomLevels.h"
#include "modules/SaveSystem.h"
#include "modules/SingleFilePolicy.h"
#include "modules/SplitFilePolicy.h"

#include "modules/AbilityFactory.h"
#include "modules/AttackAround.h"
#include "modules/AttackBooster.h"
#include "modules/Burning.h"
#include "modules/EnemyController.h"
#include "modules/EnergyCell.h"
#include "modules/Factory.h"
#include "modules/Field.h"
#include "modules/Heal.h"
#include "modules/HealthPotion.h"
#include "modules/ItemPickup.h"
#include "modules/Overload.h"
#include "modules/RangedAttack.h"
#include "modules/Robot.h"
#include "modules/Shield.h"
#include "modules/Slow.h"
#include "modules/Teleport.h"

#define CHECK(condition, description) \
	if (condition) { ++passed; std::cout << "[OK]   " << description << "\n"; } \
	else { ++failed; std::cout << "[FAIL] " << description << "\n"; }

#define CHECK_THROWS(expression, description) \
	{ bool thrown = false; try { expression; } catch (const std::exception&) { thrown = true; } \
	CHECK(thrown, description) }

namespace
{
	// Источник команд для тестов: выдаёт заранее заданные команды, потом сообщает, что ввод закрыт.
	class ScriptedInput : public CommandSource
	{
	public:
		explicit ScriptedInput(std::vector<Command> commands) : commands_(std::move(commands)) {}
		Command next() override { return position_ < commands_.size() ? commands_[position_++] : Command{}; }
		bool isClosed() const override { return position_ >= commands_.size(); }

	private:
		std::vector<Command> commands_;
		std::size_t position_ = 0;
	};

	// Визуализация для тестов: запоминает последний описанный экран.
	class RecordingView : public GameView
	{
	public:
		void show(const GameScreen& screen) override
		{
			++shown;
			hadChoice = screen.choice != nullptr;
			hadCursor = screen.cursor.has_value();
		}
		void nextViewMode() override { ++viewSwitches; }
		int shown = 0;
		int viewSwitches = 0;
		bool hadChoice = false;
		bool hadCursor = false;
	};

	Command cmd(Command::Type type, int index = 0)
	{
		return Command{type, index};
	}

	void writeFile(const std::string& path, const std::string& text)
	{
		std::ofstream(path) << text;
	}

	std::string readFile(const std::string& path)
	{
		std::ifstream file(path);
		return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
	}
}

int main()
{
	int passed = 0;
	int failed = 0;
	Random random(1);
	NullLogger logger;

	std::cout << "--- Robot ---\n";
	CHECK_THROWS(Robot(0, 10, 10, 10, 1, 1, false, 1, 1), "Робот с нулевым здоровьем не создаётся");
	{
		Robot robot(100, 20, 30, 40, 3, 3, false, 1, 1);
		robot.takeDamage(130);
		CHECK(robot.getHealth() == 0 && !robot.isAlive(), "Урон больше здоровья: здоровье 0, робот уничтожен");
		robot.heal(50);
		CHECK(robot.getHealth() == 0, "Уничтоженного робота нельзя вылечить");
	}
	{
		Robot robot(100, 20, 30, 40, 3, 3, false, 1, 1);
		robot.takeDamage(30);
		robot.heal(500);
		CHECK(robot.getHealth() == 100, "Лечение не поднимает здоровье выше максимума");
		robot.setPower(-10);
		CHECK(robot.getPower() == 0, "Энергия не опускается ниже 0");
		robot.setPower(1000);
		CHECK(robot.getPower() == 30, "Энергия не поднимается выше максимума");
		robot.setXp(-5);
		CHECK(robot.getXp() == 0, "Опыт не бывает отрицательным");
	}
	{
		Robot player(100, 20, 30, 40, 3, 3, false, 1, 1);
		Robot enemy(40, 8, 20, 50, 2, 4, true, 2, 1);
		Robot ally(100, 10, 30, 40, 3, 3, false, 1, 2);
		CHECK(player.interact(enemy) && enemy.getHealth() == 20 && player.getPower() == 25,
			"Атака врага: урон 20, потрачено 5 энергии");
		ally.takeDamage(50);
		player.interact(ally);
		CHECK(ally.getHealth() == 70, "Взаимодействие с союзником лечит его на величину атаки");
		player.interact(enemy);
		CHECK(!enemy.isAlive() && player.getXp() == 20, "Уничтожение врага даёт 20 опыта");
		player.setPower(0);
		CHECK(!player.interact(ally), "Без энергии взаимодействие невозможно");
		player.endTurn();
		CHECK(player.getPower() == 5, "В конце хода восстанавливается 5 энергии");
	}
	{
		Robot robot(100, 20, 30, 40, 3, 3, false, 1, 1);
		robot.takeDamage(60);
		robot.gainExperience(45);
		CHECK(robot.getLevel() == 2 && robot.getXp() == 5, "При 40 опыте ранг повышается, остаток опыта сохраняется");
		CHECK(robot.getAttack() == 25 && robot.getMaxHealth() == 125 && robot.getHealth() == 125,
			"Повышение ранга: характеристики +25%, здоровье восстановлено");
		robot.gainExperience(200);
		CHECK(robot.getLevel() >= 4, "Большой прирост опыта даёт сразу несколько рангов");
	}

	std::cout << "--- Cell и Field ---\n";
	CHECK_THROWS(Field(4, 10, random), "Поле меньше 5 клеток не создаётся");
	CHECK_THROWS(Field(10, 51, random), "Поле больше 50 клеток не создаётся");
	{
		Field field(10, 8, random);
		CHECK(!field.isWalkable(0, 0) && !field.isWalkable(5, 3), "Края и стена посередине непроходимы");
		CHECK(field.getCell(2, 4).getType() == Cell::Type::kSwamp && field.getCell(2, 4).getMoveCost() == 2,
			"Болото проходимо, но стоит 2 очка шагов");
		Robot onWall(10, 1, 10, 10, 1, 1, false, 0, 0);
		CHECK_THROWS(field.addRobot(onWall), "Робота нельзя поставить на стену");

		Robot robot(100, 20, 30, 40, 3, 3, false, 1, 1);
		field.addRobot(robot);
		CHECK(robot.move(-1, 0, field) == Robot::MoveResult::kBlocked && robot.getX() == 1,
			"Шаг в стену не выполняется");
		CHECK(robot.move(1, 0, field) == Robot::MoveResult::kMoved && field.getRobot(2, 1) == &robot
			&& field.getRobot(1, 1) == nullptr, "Шаг на свободную клетку переносит робота на поле");
		robot.move(0, 1, field);
		robot.move(0, 1, field);
		CHECK(robot.getMovePoints() == 0 && robot.move(0, 1, field) == Robot::MoveResult::kNoMovePoints,
			"Скорость 3: после трёх шагов очки заканчиваются");
		robot.endTurn();
		CHECK(robot.move(0, 1, field) == Robot::MoveResult::kMoved && robot.getMovePoints() == 1,
			"Вход в болото отнимает 2 очка шагов");

		Robot enemy(40, 8, 20, 50, 2, 4, true, 3, 4);
		field.addRobot(enemy);
		CHECK(robot.move(1, 0, field) == Robot::MoveResult::kInteracted && enemy.getHealth() == 20
			&& robot.getX() == 2, "Шаг на клетку с врагом - атака, робот остаётся на месте");
	}
	{
		Field field(20, 10, random);
		Robot observer(100, 20, 30, 40, 3, 2, false, 1, 1);
		field.addRobot(observer);
		field.revealAround(observer);
		CHECK(field.getCell(0, 0).isDiscovered() && !field.getCell(19, 9).isDiscovered(),
			"Видимые стены запоминаются, дальние остаются неизвестными");
		CHECK(!field.getCell(2, 2).isDiscovered(), "Обычный пол не запоминается");
	}
	{
		Field field(10, 8, random);
		Robot robot(100, 20, 30, 40, 3, 3, false, 1, 1);
		Robot enemy(40, 8, 20, 50, 2, 4, true, 3, 1);
		Robot third(40, 8, 20, 50, 2, 4, true, 8, 6);
		field.addRobot(robot);
		field.addRobot(enemy);
		field.addRobot(third);
		CHECK(field.getRobotsInRadius(2, 1, 1).size() == 2, "В радиусе 1 от клетки (2,1) два робота");
		CHECK(field.getRobotsInRadius(2, 1, 6).size() == 3, "В радиусе 6 все три робота");
		CHECK(field.getRobotsInRadius(0, 0, 0).empty(), "Радиус 0 на пустой клетке даёт пустой список");
	}

	std::cout << "--- Клетки со статусами ---\n";
	{
		Cell cell(Cell::Type::kFloor);
		cell.addStatusName(Slow::kName);
		cell.addStatusName(Shield::kName);
		CHECK(cell.hasStatuses() && cell.getStatusNames().size() == 2, "Клетка хранит до двух статусов");
		CHECK_THROWS(cell.addStatusName(Burning::kName), "Третий статус на клетку не добавляется");
		cell.setType(Cell::Type::kWall);
		CHECK(!cell.hasStatuses(), "Клетка, ставшая стеной, теряет статусы");
		CHECK_THROWS(cell.addStatusName(Slow::kName), "Стена не накладывает статусы");
		CHECK_THROWS(cell.removeStatusNameAt(0), "Нельзя убрать несуществующий статус клетки");
	}
	{
		Random bigRandom(7);
		Field field(50, 50, bigRandom);
		field.generateCellStatuses();
		int withoutStatuses = 0;
		int withOneStatus = 0;
		int withTwoStatuses = 0;
		bool wallHasStatus = false;
		for (int y = 0; y < field.getHeight(); ++y)
		{
			for (int x = 0; x < field.getWidth(); ++x)
			{
				const Cell& cell = field.getCell(x, y);
				const std::size_t count = cell.getStatusNames().size();
				if (!cell.isWalkable())
				{
					wallHasStatus = wallHasStatus || count > 0;
				}
				else if (count == 0)
				{
					++withoutStatuses;
				}
				else if (count == 1)
				{
					++withOneStatus;
				}
				else
				{
					++withTwoStatuses;
				}
			}
		}
		CHECK(!wallHasStatus, "Непроходимые клетки статусов не получают");
		CHECK(withoutStatuses > withOneStatus && withOneStatus > withTwoStatuses && withTwoStatuses > 0,
			"Чем больше статусов на клетке, тем реже такие клетки");
	}
	{
		Field field(10, 8, random);
		Robot player(100, 20, 30, 40, 3, 3, false, 1, 1);
		Robot enemy(40, 8, 20, 50, 2, 4, true, 2, 3);
		field.addRobot(player);
		field.addRobot(enemy);
		field.addCellStatus(2, 1, Slow::kName);
		field.addCellStatus(2, 1, ItemPickup::kName);
		player.move(1, 0, field);
		CHECK(player.getStatusCount() == 1 && player.getInventory()->getItemCount() == 1,
			"Шаг на клетку накладывает все её статусы: замедление и находку предмета");
		CHECK(field.getCell(2, 1).getStatusNames().size() == 1, "После наступления у клетки пропадает один статус");
		CHECK(player.takeEvents().size() >= 2, "Игроку записаны события о статусе и предмете");

		field.addCellStatus(2, 2, ItemPickup::kName);
		enemy.move(0, -1, field);
		CHECK(enemy.getStatusCount() == 0 && field.getCell(2, 2).getStatusNames().empty(),
			"Находка предмета на враге не срабатывает, но статус клетки расходуется");
		CHECK(enemy.getInventory() == nullptr, "У вражеского робота нет инвентаря");
	}

	std::cout << "--- Способности ---\n";
	{
		Field field(10, 8, random);
		Robot robot(100, 20, 30, 40, 3, 3, false, 1, 1);
		field.addRobot(robot);
		CHECK(robot.useAbility(0, field) == Robot::UseResult::kNoSuchAbility, "Нет способности - нельзя применить");
		CHECK_THROWS(robot.addAbility(nullptr), "Пустую способность добавить нельзя");

		robot.takeDamage(90);
		robot.addAbility(std::make_unique<Heal>());
		CHECK(robot.useAbility(0, field) == Robot::UseResult::kUsed && robot.getHealth() == 30
			&& robot.getPower() == 25, "Лечение: +20 здоровья, 5 энергии");
		robot.setHealth(95);
		robot.useAbility(0, field);
		CHECK(robot.getHealth() == 100 && robot.getStatusCount() == 1, "Лечение сверх максимума даёт щит");
		robot.takeDamage(15);
		CHECK(robot.getHealth() == 100 && robot.getStatusCount() == 0, "Щит размером с излишек поглощает урон и исчезает");
		robot.setPower(4);
		CHECK(robot.useAbility(0, field) == Robot::UseResult::kNoPower, "Без энергии способность не применяется");
		CHECK(robot.getAbilityCount() == 1 && robot.hasAbility(Heal::kName)
			&& !robot.hasAbility(Teleport::kName), "Робот знает, какие способности у него есть");
	}
	{
		Field field(10, 8, random);
		Robot player(100, 20, 30, 40, 3, 3, false, 3, 3);
		Robot first(40, 8, 20, 50, 2, 4, true, 4, 3);
		Robot second(40, 8, 20, 50, 2, 4, true, 3, 4);
		Robot far(40, 8, 20, 50, 2, 4, true, 3, 6);
		field.addRobot(player);
		field.addRobot(first);
		field.addRobot(second);
		field.addRobot(far);
		player.addAbility(std::make_unique<AttackAround>());
		CHECK(player.useAbility(0, field) == Robot::UseResult::kUsed, "Удар вокруг применяется");
		CHECK(first.getHealth() == 30 && second.getHealth() == 30 && far.getHealth() == 40,
			"Удар вокруг бьёт всех врагов в радиусе 1 и не трогает дальних");
		CHECK(player.getPower() == 22, "Удар вокруг стоит 8 энергии");
		CHECK(first.getStatusCount() == 1 && second.getStatusCount() == 1, "Удар вокруг накладывает перегрузку");
		first.addAbility(std::make_unique<Heal>());
		CHECK(first.useAbility(0, field) == Robot::UseResult::kOverloaded && first.getPower() == 20,
			"Перегруженный робот не применяет способность, энергия не тратится");
		CHECK(first.useAbility(0, field) == Robot::UseResult::kUsed, "Перегрузка пропадает после одной попытки");

		field.removeRobot(first);
		field.removeRobot(second);
		player.setPower(30);
		CHECK(player.useAbility(0, field) == Robot::UseResult::kFailed && player.getPower() == 30,
			"Удар вокруг без целей не срабатывает и не тратит энергию");
		AttackAround upgraded;
		upgraded.upgrade();
		CHECK(upgraded.getUpgradeDescription().find("сейчас 2") != std::string::npos, "Улучшение увеличивает радиус удара");
	}
	{
		Field field(10, 8, random);
		Robot player(100, 20, 30, 40, 3, 3, false, 3, 3);
		Robot target(40, 8, 20, 50, 2, 4, true, 6, 3);
		Robot tooFar(40, 8, 20, 50, 2, 4, true, 7, 3);
		Robot ally(100, 10, 30, 40, 3, 3, false, 2, 3);
		field.addRobot(player);
		field.addRobot(target);
		field.addRobot(tooFar);
		field.addRobot(ally);
		player.addAbility(std::make_unique<RangedAttack>());
		CHECK(player.useAbility(0, field) == Robot::UseResult::kFailed, "Дальний удар без выбранной цели не срабатывает");
		CHECK(player.useAbility(0, field, std::make_pair(7, 3)) == Robot::UseResult::kFailed, "Цель дальше 3 клеток недоступна");
		CHECK(player.useAbility(0, field, std::make_pair(4, 3)) == Robot::UseResult::kFailed, "Пустая клетка не цель");
		CHECK(player.useAbility(0, field, std::make_pair(2, 3)) == Robot::UseResult::kFailed, "Союзника бить нельзя");
		CHECK(player.getPower() == 30, "Неудачные применения не тратят энергию");
		CHECK(player.useAbility(0, field, std::make_pair(6, 3)) == Robot::UseResult::kUsed && target.getHealth() == 25
			&& player.getPower() == 20, "Дальний удар: 15 урона, 10 энергии");
		CHECK(target.getStatusCount() == 1, "Дальний удар поджигает цель");
		target.endTurn();
		CHECK(target.getHealth() == 22, "Горение наносит 3 урона в конце хода");
		RangedAttack upgraded;
		upgraded.upgrade();
		CHECK(upgraded.getUpgradeDescription().find("сейчас 20") != std::string::npos, "Улучшение увеличивает урон дальнего удара");
	}
	{
		Field field(10, 8, random);
		Robot player(100, 20, 30, 40, 3, 3, false, 1, 1);
		Robot blocker(40, 8, 20, 50, 2, 4, true, 3, 1);
		field.addRobot(player);
		field.addRobot(blocker);
		field.addCellStatus(6, 1, Slow::kName);
		player.addAbility(std::make_unique<Teleport>());
		CHECK(player.useAbility(0, field, std::make_pair(7, 1)) == Robot::UseResult::kFailed, "Телепорт дальше 5 клеток невозможен");
		CHECK(player.useAbility(0, field, std::make_pair(5, 3)) == Robot::UseResult::kFailed, "Телепорт в стену невозможен");
		CHECK(player.useAbility(0, field, std::make_pair(3, 1)) == Robot::UseResult::kFailed, "Телепорт на занятую клетку невозможен");
		CHECK(player.getPower() == 30 && player.getX() == 1, "Неудачный телепорт не тратит энергию и не двигает робота");
		CHECK(player.useAbility(0, field, std::make_pair(6, 1)) == Robot::UseResult::kUsed && player.getX() == 6
			&& field.getRobot(6, 1) == &player && field.getRobot(1, 1) == nullptr && player.getPower() == 20,
			"Телепорт на свободную клетку в радиусе 5");
		CHECK(player.getStatusCount() == 1, "Телепорт на клетку со статусом накладывает его");
	}
	{
		Heal heal;
		heal.upgrade();
		heal.upgrade();
		heal.upgrade();
		CHECK(!heal.canUpgrade() && heal.getUpgradeDescription().find("сейчас 50") != std::string::npos,
			"Лечение улучшается три раза: 20 -> 50");
		CHECK_THROWS(heal.upgrade(), "Сверх предела способность не улучшается");
		Teleport teleport;
		teleport.upgrade();
		CHECK(teleport.getCost() == 8, "Улучшение телепортации снижает стоимость на 2");
		teleport.upgrade();
		teleport.upgrade();
		CHECK(teleport.getCost() == 4 && !teleport.canUpgrade(), "Стоимость телепортации не падает ниже 4");
	}
	{
		AbilityFactory factory(random);
		CHECK(factory.createByName(Teleport::kName)->getName() == Teleport::kName
			&& !factory.createByName(AttackAround::kName)->requiresTarget()
			&& factory.createByName(RangedAttack::kName)->requiresTarget()
			&& factory.createByName(Teleport::kName)->requiresTarget()
			&& !factory.createByName(Heal::kName)->requiresTarget(),
			"Фабрика создаёт способности по названию и знает, нужна ли цель");
		CHECK_THROWS(factory.createByName("Несуществующая"), "Неизвестная способность не создаётся");
		bool hasHeal = false;
		bool hasTeleport = false;
		bool hasOther = false;
		for (int attempt = 0; attempt < 40; ++attempt)
		{
			const std::string name = factory.createRandomEnemyAbility()->getName();
			hasHeal = hasHeal || name == Heal::kName;
			hasTeleport = hasTeleport || name == Teleport::kName;
			hasOther = hasOther || (name != Heal::kName && name != Teleport::kName);
		}
		CHECK(hasHeal && hasTeleport && !hasOther, "Враги получают случайно только Лечение или Телепортацию");
		CHECK(factory.getCount() == 4, "Для выбора игроку доступны четыре способности");
	}

	std::cout << "--- Статусы ---\n";
	{
		Field field(10, 8, random);
		Robot robot(100, 20, 30, 40, 3, 3, false, 1, 1);
		Robot neighbour(40, 8, 20, 50, 2, 4, true, 1, 2);
		field.addRobot(robot);
		field.addRobot(neighbour);
		CHECK_THROWS(Slow(0), "Замедление с нулевой длительностью не создаётся");
		robot.addStatus(std::make_unique<Slow>(1));
		CHECK(robot.move(1, 0, field) == Robot::MoveResult::kSlowed && robot.getX() == 1, "Замедление запрещает передвижение");
		CHECK(robot.move(0, 1, field) == Robot::MoveResult::kInteracted, "Замедленный робот может атаковать соседа");
		robot.endTurn();
		CHECK(robot.getStatusCount() == 0 && robot.move(1, 0, field) == Robot::MoveResult::kMoved,
			"Замедление пропадает в конце хода");
		robot.addStatus(std::make_unique<Slow>(1));
		robot.addStatus(std::make_unique<Slow>(1));
		robot.endTurn();
		CHECK(robot.move(1, 0, field) == Robot::MoveResult::kSlowed, "Два замедления длятся два хода: первый ход");
		robot.endTurn();
		CHECK(robot.move(1, 0, field) == Robot::MoveResult::kMoved, "Два замедления длятся два хода: после них движение свободно");
	}
	{
		Field field(10, 8, random);
		Robot robot(100, 20, 30, 40, 3, 3, false, 1, 1);
		field.addRobot(robot);
		robot.addAbility(std::make_unique<Heal>());
		robot.takeDamage(50);
		robot.addStatus(std::make_unique<Overload>());
		robot.addStatus(std::make_unique<Overload>());
		CHECK(robot.getStatusCount() == 1, "Несколько перегрузок работают как одна");
		CHECK(robot.useAbility(0, field) == Robot::UseResult::kOverloaded && robot.getHealth() == 50
			&& robot.getPower() == 30, "Перегрузка блокирует способность без траты энергии");
		CHECK(robot.useAbility(0, field) == Robot::UseResult::kUsed, "Следующая попытка проходит");
	}
	{
		Robot robot(100, 20, 30, 40, 3, 3, false, 1, 1);
		CHECK_THROWS(Burning(0, 3), "Горение с нулевой длительностью не создаётся");
		robot.addStatus(std::make_unique<Burning>(2, 3));
		robot.endTurn();
		robot.endTurn();
		CHECK(robot.getHealth() == 94 && robot.getStatusCount() == 0, "Горение: урон 3 в конце каждого из двух ходов");
		robot.endTurn();
		CHECK(robot.getHealth() == 94, "После окончания горение урона не наносит");
		robot.addStatus(std::make_unique<Burning>(2, 3));
		robot.addStatus(std::make_unique<Burning>(2, 3));
		for (int turn = 0; turn < 5; ++turn)
		{
			robot.endTurn();
		}
		CHECK(robot.getHealth() == 82, "Два горения продлевают длительность до четырёх ходов");
	}
	{
		Robot robot(100, 20, 30, 40, 3, 3, false, 1, 1);
		CHECK_THROWS(Shield(0), "Щит нулевого размера не создаётся");
		robot.addStatus(std::make_unique<Shield>(10));
		robot.takeDamage(4);
		CHECK(robot.getHealth() == 100 && robot.getStatusCount() == 1, "Щит поглощает урон меньше своего размера");
		robot.addStatus(std::make_unique<Shield>(5));
		robot.takeDamage(20);
		CHECK(robot.getHealth() == 91 && robot.getStatusCount() == 0,
			"Щиты складываются (6 + 5), разница урона 9 идёт в здоровье, щит исчезает");
	}
	{
		Robot robot(100, 20, 30, 40, 3, 3, false, 1, 1);
		robot.takeDamage(70);
		HealthPotion potion;
		potion.use(robot);
		CHECK(robot.getHealth() == 60, "Аптечка лечит на 30");
		EnergyCell cell;
		robot.setPower(0);
		cell.use(robot);
		CHECK(robot.getPower() == 15, "Батарея восстанавливает 15 энергии");
		AttackBooster booster;
		booster.use(robot);
		CHECK(robot.getAttack() == 30, "Усилитель повышает атаку на 10");
		robot.endTurn();
		robot.endTurn();
		CHECK(robot.getAttack() == 30, "Усиление действует три хода");
		robot.endTurn();
		CHECK(robot.getAttack() == 20, "После трёх ходов атака возвращается");
	}

	std::cout << "--- Инвентарь и ранги ---\n";
	{
		Robot player(100, 20, 30, 40, 3, 3, false, 1, 1);
		Robot enemy(40, 8, 20, 50, 2, 4, true, 2, 1);
		Inventory* inventory = player.getInventory();
		CHECK(inventory != nullptr && enemy.getInventory() == nullptr, "Инвентарь есть только у игрока");
		CHECK_THROWS(inventory->addItem(nullptr), "Пустой предмет в инвентарь не кладётся");
		inventory->addItem(std::make_unique<HealthPotion>());
		inventory->addItem(std::make_unique<EnergyCell>());
		std::unique_ptr<Item> taken = inventory->takeItem(0);
		CHECK(inventory->getItemCount() == 1 && taken->getName().find("Аптечка") != std::string::npos,
			"Предмет изымается из инвентаря");
		CHECK_THROWS(inventory->takeItem(5), "Несуществующий предмет изъять нельзя");

		player.gainExperience(45);
		CHECK(player.takePendingUpgrade() && !player.takePendingUpgrade(), "Повышение ранга даёт одну награду на уровень");
		enemy.gainExperience(60);
		CHECK(enemy.getLevel() == 2 && !enemy.takePendingUpgrade(), "Враги наград за ранг не выбирают");
		player.recordEvent("событие");
		enemy.recordEvent("событие");
		CHECK(player.takeEvents().size() == 1 && enemy.takeEvents().empty(), "Журнал событий ведётся только для игрока");
	}

	std::cout << "--- Factory ---\n";
	{
		Field field(10, 8, random);
		Factory factory(6, 2, 3);
		CHECK_THROWS(factory.produceRobot(5, 5), "Завод не выпускает робота раньше срока");
		CHECK(!factory.advanceTurn() && !factory.advanceTurn() && factory.advanceTurn(),
			"Период 3: завод готов на третьем ходу");
		const std::optional<std::pair<int, int>> exit = factory.findExit(field);
		CHECK(exit.has_value() && !factory.occupies(exit->first, exit->second) && field.isFree(exit->first, exit->second),
			"Место выхода - свободная клетка рядом с заводом");
		Robot* produced = factory.produceRobot(exit->first, exit->second);
		CHECK(produced->isEnemy() && !factory.advanceTurn(), "Выпущен вражеский робот, счётчик сброшен");
		delete produced;
		CHECK_THROWS(Factory(1, 1, 0), "Завод с нулевым периодом не создаётся");
	}

	std::cout << "--- EnemyController ---\n";
	{
		Field field(10, 8, random);
		Robot player(100, 20, 30, 40, 3, 3, false, 1, 1);
		Robot enemy(40, 8, 20, 50, 2, 4, true, 4, 1);
		Robot farEnemy(40, 8, 20, 50, 2, 1, true, 8, 6);
		field.addRobot(player);
		field.addRobot(enemy);
		field.addRobot(farEnemy);
		EnemyController controller(logger);
		controller.takeTurn(enemy, player, field);
		CHECK(enemy.getX() == 2 && enemy.getY() == 1, "Враг в зоне видимости идёт к игроку");
		enemy.endTurn();
		controller.takeTurn(enemy, player, field);
		CHECK(player.getHealth() == 92, "Дойдя до игрока, враг атакует");
		controller.takeTurn(farEnemy, player, field);
		CHECK(farEnemy.getX() == 8 && farEnemy.getY() == 6, "Враг, не видящий игрока, стоит на месте");
	}
	{
		Field field(10, 8, random);
		Robot player(100, 20, 30, 40, 3, 3, false, 1, 1);
		Robot healer(40, 8, 20, 50, 2, 1, true, 8, 6);
		field.addRobot(player);
		field.addRobot(healer);
		healer.addAbility(std::make_unique<Heal>());
		healer.takeDamage(30);
		EnemyController controller(logger);
		controller.takeTurn(healer, player, field);
		CHECK(healer.getHealth() == 30 && healer.getPower() == 15, "Раненый враг лечится, пока здоровье не превысит половину");
	}
	{
		Field field(10, 8, random);
		Robot player(100, 20, 30, 40, 3, 3, false, 1, 1);
		Robot teleporter(40, 8, 20, 50, 2, 4, true, 5, 1);
		field.addRobot(player);
		field.addRobot(teleporter);
		teleporter.addAbility(std::make_unique<Teleport>());
		EnemyController controller(logger);
		controller.takeTurn(teleporter, player, field);
		CHECK(teleporter.distanceTo(player.getX(), player.getY()) == 1
			&& player.getHealth() == 92, "Враг с телепортацией перемещается к игроку и атакует");
	}


	std::cout << "--- Управление ---\n";
	{
		ControlConfig config;
		CHECK(config.getCommand('w').type == Command::Type::kMoveUp, "По умолчанию w - шаг вверх");
		CHECK(config.getCommand('3') == cmd(Command::Type::kChoose, 3), "Цифра - выбор с номером");
		CHECK(config.getCommand('~').type == Command::Type::kNone, "Незнакомая клавиша - нет команды");
		std::string error;
		std::string text = readFile("controls.txt");
		writeFile("test_controls.tmp", text);
		CHECK(config.loadFromFile("test_controls.tmp", error), "Корректный файл управления принимается");
		std::string remapped = text;
		remapped.replace(remapped.find("MoveUp w"), 8, "MoveUp t");
		writeFile("test_controls.tmp", remapped);
		CHECK(config.loadFromFile("test_controls.tmp", error) && config.getCommand('t').type == Command::Type::kMoveUp
			&& config.getCommand('w').type == Command::Type::kNone, "Клавиши переназначаются из файла");
		std::string duplicate = text;
		duplicate.replace(duplicate.find("MoveUp w"), 8, "MoveUp s");
		writeFile("test_controls.tmp", duplicate);
		CHECK(!config.loadFromFile("test_controls.tmp", error) && !error.empty(), "Одна клавиша на две команды - отказ с причиной");
		CHECK(config.getCommand('t').type == Command::Type::kMoveUp, "После отказа управление не изменилось");
		writeFile("test_controls.tmp", text + "MoveUp y\n");
		CHECK(!config.loadFromFile("test_controls.tmp", error), "Несколько клавиш на одну команду - отказ");
		writeFile("test_controls.tmp", text.substr(text.find('\n') + 1));
		CHECK(!config.loadFromFile("test_controls.tmp", error), "Команда без клавиши - отказ");
		writeFile("test_controls.tmp", text + "Dance z\n");
		CHECK(!config.loadFromFile("test_controls.tmp", error), "Неизвестная команда - отказ");
		CHECK(!config.loadFromFile("no_such_file.tmp", error), "Нет файла - отказ");
		config.resetToDefault();
		CHECK(config.getCommand('w').type == Command::Type::kMoveUp, "resetToDefault возвращает стандартное управление");
		std::remove("test_controls.tmp");
		std::istringstream keys("w \n3\nz");
		KeyboardInput keyboard(keys, config);
		CHECK(keyboard.next().type == Command::Type::kMoveUp && keyboard.next().index == 3
			&& keyboard.next().type == Command::Type::kNone, "KeyboardInput превращает клавиши в команды");
		CHECK(keyboard.next().type == Command::Type::kNone && keyboard.isClosed(), "В конце потока ввод закрыт");
	}

	std::cout << "--- Сложность и уровни ---\n";
	{
		Random rules(5);
		RuleSet none = Difficulty("a", 100, 0).rollRules(rules);
		RuleSet all = Difficulty("b", 100, 100).rollRules(rules);
		CHECK(!none.isOneAbilityPerTurn() && !none.isRandomStatusEachTurn() && !none.isKeepStatusesBetweenLevels()
			&& !none.isNoUpgrades() && none.describe().empty(), "Шанс 0: модификаторов нет");
		CHECK(all.isOneAbilityPerTurn() && all.isRandomStatusEachTurn() && all.isKeepStatusesBetweenLevels()
			&& all.isNoUpgrades() && all.describe().size() == 4, "Шанс 100: включены все модификаторы");
		RandomLevelGenerator generator;
		Random generation(9);
		int previousEnemies = 0;
		bool isGrowing = true;
		for (int number = 1; number <= 8; number += 3)
		{
			LevelBlueprint blueprint = generator.generate(number, generation);
			int enemies = static_cast<int>(blueprint.enemies.size());
			isGrowing = isGrowing && enemies >= previousEnemies && blueprint.width > 0;
			previousEnemies = enemies;
		}
		CHECK(isGrowing, "С номером уровня врагов не становится меньше");
		LevelBlueprint first = generator.generate(1, generation);
		LevelBlueprint late = generator.generate(10, generation);
		int firstRank = 0;
		int lateRank = 0;
		for (const auto& enemy : first.enemies) firstRank += enemy.rank;
		for (const auto& enemy : late.enemies) lateRank += enemy.rank;
		CHECK(lateRank > firstRank && late.oneStatusPercent >= first.oneStatusPercent, "Поздние уровни сложнее: ранги выше");
		RandomLevels<2> twoLevels;
		CHECK(!twoLevels.isLast(1) && twoLevels.isLast(2) && twoLevels.isValidLevel(2) && !twoLevels.isValidLevel(3),
			"RandomLevels<N> заканчивается ровно на N-м уровне");
		CHECK(!InfiniteLevels().isLast(1000), "Бесконечный режим не заканчивается");
		writeFile("test_levels.tmp", "level\n######\n#P..1#\n#....#\n#....#\n######\nend\n");
		CHECK(FixedLevels("test_levels.tmp").getLevelCount() == 1, "Уровень читается из файла");
		writeFile("test_levels.tmp", "level\n######\n#...1#\n#....#\n#....#\n######\nend\n");
		CHECK_THROWS(FixedLevels("test_levels.tmp"), "Уровень без старта игрока отвергается");
		writeFile("test_levels.tmp", "level\n######\n#P?.1#\n#....#\n#....#\n######\nend\n");
		CHECK_THROWS(FixedLevels("test_levels.tmp"), "Неизвестный символ карты отвергается");
		writeFile("test_levels.tmp", "level\n######\n#P..1#\n#....#\n#....#\n#####\nend\n");
		CHECK_THROWS(FixedLevels("test_levels.tmp"), "Строки разной длины отвергаются");
		CHECK_THROWS(FixedLevels("no_such_file.tmp"), "Нет файла уровней - исключение");
		std::remove("test_levels.tmp");
	}

	std::cout << "--- Game ---\n";
	{
		Random gameRandom(3);
		NullLogger nullLogger;
		RecordingView view;
		Game<RandomLevels<2>> game(RandomLevels<2>(), Difficulty("t", 100, 0), gameRandom, nullLogger);
		ScriptedInput input({cmd(Command::Type::kMenu)});
		CHECK(game.run(input, view) == Game<RandomLevels<2>>::Outcome::kMenu, "Команда меню завершает игру выходом в меню");
		CHECK(view.hadChoice, "В начале игры показан выбор первой способности");
		ScriptedInput closed({});
		CHECK(game.run(closed, view) == Game<RandomLevels<2>>::Outcome::kQuit, "Закрытый ввод - kQuit");
		ScriptedInput save({cmd(Command::Type::kChoose, 1), cmd(Command::Type::kSave), cmd(Command::Type::kLoad)});
		CHECK(game.run(save, view) == Game<RandomLevels<2>>::Outcome::kSaveRequested, "Команда сохранения возвращается наружу");
		CHECK(game.run(save, view) == Game<RandomLevels<2>>::Outcome::kLoadRequested, "Команда загрузки возвращается наружу");
		ScriptedInput viewing({cmd(Command::Type::kNextViewMode)});
		game.run(viewing, view);
		CHECK(view.viewSwitches == 1, "Смена режима отображения передаётся визуализации");
		ScriptedInput invalid({cmd(Command::Type::kChoose, 9)});
		game.run(invalid, view);
		CHECK(game.getState().getLevelNumber() == 1 && game.getState().getTurn() == 1, "Неверный номер способности ничего не меняет");
	}
	{
		// Два уровня из файла: на первом слабый враг рядом со стартом, на втором враг подальше.
		writeFile("test_levels.tmp", "level\n######\n#P1..#\n#....#\n#....#\n######\nend\n"
			"level\n#######\n#P...4#\n#.....#\n#.....#\n#######\nend\n");
		Random gameRandom(4);
		NullLogger nullLogger;
		RecordingView view;
		Game<FixedLevels> game(FixedLevels("test_levels.tmp"), Difficulty("t", 20, 0), gameRandom, nullLogger);
		std::vector<Command> commands = {cmd(Command::Type::kChoose, 1)};
		for (int step = 0; step < 4; ++step)
		{
			commands.push_back(cmd(Command::Type::kMoveRight));
		}
		ScriptedInput attack(commands);
		const int hpBefore = game.getState().getPlayer().getMaxHealth();
		game.run(attack, view);
		GameState& state = game.getState();
		CHECK(state.getLevelNumber() == 2, "Враг первого уровня побеждён: переход на второй уровень");
		CHECK(state.getPlayer().getAbilityCount() == 1 && state.getPlayer().getHealth() <= hpBefore,
			"Способности и здоровье переносятся на следующий уровень");
		CHECK(state.getLevel().getEnemyCount() == 1 && state.getLevel().getField().getWidth() == 7,
			"На новом уровне новое поле и новый враг");
		std::remove("test_levels.tmp");
	}
	{
		// Победа: один уровень со слабым врагом рядом со стартом.
		writeFile("test_levels.tmp", "level\n######\n#P1..#\n#....#\n#....#\n######\nend\n");
		Random gameRandom(4);
		NullLogger nullLogger;
		RecordingView view;
		Game<FixedLevels> game(FixedLevels("test_levels.tmp"), Difficulty("t", 20, 0), gameRandom, nullLogger);
		std::vector<Command> commands = {cmd(Command::Type::kChoose, 1)};
		for (int step = 0; step < 4; ++step)
		{
			commands.push_back(cmd(Command::Type::kMoveRight));
		}
		ScriptedInput pick(commands);
		CHECK(game.run(pick, view) == Game<FixedLevels>::Outcome::kVictory, "Пройден последний уровень - победа");
		std::remove("test_levels.tmp");
	}
	{
		// Бездействующий игрок проигрывает в любом режиме.
		Random gameRandom(11);
		NullLogger nullLogger;
		RecordingView view;
		Game<InfiniteLevels> game(InfiniteLevels(), Difficulty("t", 300, 0), gameRandom, nullLogger);
		ScriptedInput pick({cmd(Command::Type::kChoose, 1)});
		game.run(pick, view);
		game.getState().getPlayer().takeDamage(game.getState().getPlayer().getHealth());
		ScriptedInput endTurn({cmd(Command::Type::kEndTurn)});
		CHECK(game.run(endTurn, view) == Game<InfiniteLevels>::Outcome::kDefeat, "Уничтоженный робот игрока - поражение");
	}
	{
		// Прицел: способность с целью требует выбора клетки, отмена не тратит ход.
		Random gameRandom(7);
		NullLogger nullLogger;
		RecordingView view;
		Game<RandomLevels<2>> game(RandomLevels<2>(), Difficulty("t", 100, 0), gameRandom, nullLogger);
		Robot& player = game.getState().getPlayer();
		ScriptedInput pick({cmd(Command::Type::kChoose, 1)});
		game.run(pick, view);
		player.addAbility(std::make_unique<RangedAttack>());
		const std::size_t rangedIndex = player.getAbilityCount();
		ScriptedInput aim({cmd(Command::Type::kChoose, static_cast<int>(rangedIndex)), cmd(Command::Type::kMoveRight)});
		game.run(aim, view);
		CHECK(view.hadCursor, "При выборе цели на экране есть прицел");
		const int turn = game.getState().getTurn();
		ScriptedInput cancel({cmd(Command::Type::kCancel)});
		game.run(cancel, view);
		CHECK(!view.hadCursor && game.getState().getTurn() == turn, "Отмена прицела не тратит ход");
	}

	std::cout << "--- Сохранение и загрузка ---\n";
	{
		NullLogger nullLogger;
		Random gameRandom(21);
		AbilityFactory factory(gameRandom);
		SaveSystem saves(gameRandom, factory, nullLogger);
		RecordingView view;
		Game<InfiniteLevels> game(InfiniteLevels(), Difficulty("Обычная", 100, 100), gameRandom, nullLogger);
		ScriptedInput play({cmd(Command::Type::kChoose, 1), cmd(Command::Type::kMoveRight), cmd(Command::Type::kMoveDown),
			cmd(Command::Type::kEndTurn)});
		game.run(play, view);
		GameState& state = game.getState();
		saves.save(state, game.getModeName(), gameRandom, "test_save.tmp");
		std::ostringstream savedRandom;
		gameRandom.save(savedRandom);
		CHECK(saves.readModeName("test_save.tmp") == "infinite", "Режим игры читается из сохранения");
		SaveSystem::LoadedGame loaded = saves.load("test_save.tmp", "infinite");
		const GameState& copy = *loaded.state;
		CHECK(copy.getLevelNumber() == state.getLevelNumber() && copy.getTurn() == state.getTurn()
			&& copy.getPlayer().getHealth() == state.getPlayer().getHealth()
			&& copy.getPlayer().getX() == state.getPlayer().getX() && copy.getPlayer().getY() == state.getPlayer().getY()
			&& copy.getPlayer().getAbilityCount() == state.getPlayer().getAbilityCount()
			&& copy.getPlayer().getStatusCount() == state.getPlayer().getStatusCount()
			&& copy.getLevel().getEnemyCount() == state.getLevel().getEnemyCount(), "Загруженная партия совпадает с сохранённой");
		CHECK(copy.getRules().describe() == state.getRules().describe() && copy.getDifficulty().getName() == "Обычная",
			"Сложность и модификаторы сохраняются");
		bool isFieldSame = true;
		for (int y = 0; y < state.getLevel().getField().getHeight(); ++y)
		{
			for (int x = 0; x < state.getLevel().getField().getWidth(); ++x)
			{
				const Cell& a = state.getLevel().getField().getCell(x, y);
				const Cell& b = copy.getLevel().getField().getCell(x, y);
				isFieldSame = isFieldSame && a.getType() == b.getType() && a.isDiscovered() == b.isDiscovered()
					&& a.getStatusNames() == b.getStatusNames();
			}
		}
		CHECK(isFieldSame, "Поле, открытые клетки и статусы клеток сохраняются");
		CHECK(loaded.randomState.find(savedRandom.str()) != std::string::npos, "Состояние генератора случайных чисел сохраняется");

		// Неудачные загрузки не меняют ничего.
		const int turnBefore = game.getState().getTurn();
		CHECK_THROWS(saves.load("no_such_file.tmp", "infinite"), "Нет файла сохранения - исключение");
		CHECK_THROWS(saves.load("test_save.tmp", "fixed"), "Сохранение другого режима отклоняется");
		std::string text = readFile("test_save.tmp");
		writeFile("test_bad.tmp", text.substr(0, text.size() / 2));
		CHECK_THROWS(saves.load("test_bad.tmp", "infinite"), "Обрезанное сохранение отклоняется");
		std::string corrupted = text;
		corrupted.replace(corrupted.find("robot 0"), 7, "robot 5");
		writeFile("test_bad.tmp", corrupted);
		CHECK_THROWS(saves.load("test_bad.tmp", "infinite"), "Неверный признак робота отклоняется");
		writeFile("test_bad.tmp", "мусор");
		CHECK_THROWS(saves.load("test_bad.tmp", "infinite"), "Файл неверного формата отклоняется");
		std::string badAbility = text;
		badAbility.replace(badAbility.find("abilities 1\n\"") + 12, 1, "Z");
		writeFile("test_bad.tmp", badAbility);
		CHECK_THROWS(saves.load("test_bad.tmp", "infinite"), "Неизвестная способность в файле отклоняется");
		CHECK(game.getState().getTurn() == turnBefore, "После неудачной загрузки текущая партия не изменилась");
		CHECK_THROWS(game.restore(nullptr), "Пустое состояние восстановить нельзя");

		game.restore(std::move(loaded.state));
		CHECK(game.getState().getTurn() == turnBefore, "restore принимает подходящее состояние");
		std::remove("test_save.tmp");
		std::remove("test_bad.tmp");
	}

	std::cout << "--- Журнал ---\n";
	{
		std::remove("robot_game_info.log");
		std::remove("robot_game_errors.log");
		FileLogger<SplitFilePolicy> split;
		split.log(LogLevel::kGameInfo, "ход");
		split.log(LogLevel::kProgramError, "сбой");
		split.setEnabledLevels({LogLevel::kGameError});
		split.log(LogLevel::kGameInfo, "не должно попасть");
		split.log(LogLevel::kGameError, "плохой ход");
		std::string info = readFile("robot_game_info.log");
		std::string errors = readFile("robot_game_errors.log");
		CHECK(info.find("ход") != std::string::npos && info.find("не должно") == std::string::npos
			&& errors.find("сбой") != std::string::npos && errors.find("плохой ход") != std::string::npos,
			"SplitFilePolicy: информация и ошибки в разных файлах, отключённые уровни не пишутся");
		std::remove("robot_game_info.log");
		std::remove("robot_game_errors.log");
		FileLogger<SingleFilePolicy> single;
		single.log(LogLevel::kProgramInfo, "раз");
		single.log(LogLevel::kGameError, "два");
		SingleFilePolicy policy;
		std::string all = readFile(policy.getFileName(LogLevel::kProgramInfo));
		CHECK(policy.getFileName(LogLevel::kGameError) == policy.getFileName(LogLevel::kProgramInfo)
			&& all.find("раз") != std::string::npos && all.find("два") != std::string::npos,
			"SingleFilePolicy: всё в одном файле");
		std::remove(policy.getFileName(LogLevel::kProgramInfo).c_str());
		FileLogger<SingleFilePolicy> silent({});
		silent.log(LogLevel::kProgramInfo, "тишина");
		CHECK(!std::ifstream(policy.getFileName(LogLevel::kProgramInfo)).good(), "Без включённых уровней файл не создаётся");
	}

	std::cout << "--- Приложение ---\n";
	{
		Random appRandom(2);
		NullLogger nullLogger;
		std::ostringstream output;
		std::istringstream input("абв\n5\n");
		Application app(input, output, appRandom, nullLogger);
		app.run();
		CHECK(output.str().find("Главное меню") != std::string::npos && output.str().find("Введите номер") != std::string::npos,
			"Меню повторяет запрос при неверном вводе и выходит по пункту «Выход»");
	}
	{
		Random appRandom(2);
		NullLogger nullLogger;
		std::ostringstream output;
		std::istringstream input("1\n4\n2\n1\nd\nk\n\nq\n5\n");
		std::remove("savegame.txt");
		Application app(input, output, appRandom, nullLogger);
		app.run();
		CHECK(std::ifstream("savegame.txt").good() && readFile("savegame.txt").find("infinite") != std::string::npos,
			"Новая бесконечная игра: выбор способности, сохранение, выход в меню");
		std::istringstream again("2\n\nq\n5\n");
		std::ostringstream secondOutput;
		Application second(again, secondOutput, appRandom, nullLogger);
		second.run();
		CHECK(secondOutput.str().find("Уровень 1") != std::string::npos && secondOutput.str().find("Ход") != std::string::npos,
			"Сохранение загружается из главного меню");
		std::istringstream broken("2\nno_such_file.tmp\n5\n");
		std::ostringstream brokenOutput;
		Application third(broken, brokenOutput, appRandom, nullLogger);
		third.run();
		CHECK(brokenOutput.str().find("Ошибка загрузки") != std::string::npos, "Неудачная загрузка из меню сообщает об ошибке");
		std::remove("savegame.txt");
	}
	std::cout << "\nПройдено: " << passed << ", провалено: " << failed << "\n";
	return failed == 0 ? 0 : 1;
}
