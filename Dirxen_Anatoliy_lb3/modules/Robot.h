#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "Ability.h"
#include "Inventory.h"
#include "Status.h"
#include "StatusSet.h"

class Field;

class Robot
{
public:
	enum class MoveResult
	{
		kMoved,
		kInteracted,
		kBlocked,
		kNoMovePoints,
		kNoPower,
		kSlowed
	};

	enum class UseResult
	{
		kUsed,
		kNoSuchAbility,
		kNoPower,
		kOverloaded,
		kFailed
	};

	Robot(int maxHealth,
		int attack,
		int maxPower,
		int xpNextLevel,
		int speed,
		int visionRange,
		bool enemy,
		int x,
		int y);

	void setHealth(int health);
	void setPower(int power);
	void setXp(int xp);

	void takeDamage(int damage);
	void heal(int amount);
	void gainExperience(int amount);

	// Наносит урон цели; за уничтожение цели начисляется опыт.
	void attack(Robot& target, int damage);
	// Возвращает false, если не хватило энергии.
	bool interact(Robot& other);
	bool isHostileTo(const Robot& other) const;
	// Живой враг, которого можно атаковать способностью.
	bool canTarget(const Robot& other) const;

	MoveResult move(int dx, int dy, Field& field);
	// Мгновенное перемещение на свободную клетку; false, если клетка недоступна.
	bool teleportTo(int targetX, int targetY, Field& field);

	void endTurn();

	// Для врагов высокого ранга: поднимает уровень, пока он не станет равен заданному.
	void raiseLevelTo(int level);
	// Переход на новый уровень игры: энергия восстанавливается, очки хода сбрасываются,
	// статусы снимаются (если не нужно их сохранять), робот встаёт на стартовую клетку.
	void startNextLevel(bool keepStatuses, int startX, int startY);
	// Восстановление из сохранения: поля, которые нельзя задать через конструктор и сеттеры.
	void restoreProgress(int level, int movePoints, int pendingUpgradeCount);

	void addAbility(std::unique_ptr<Ability> ability);
	// Цель (клетка поля) передаётся только способностям, которым она нужна.
	UseResult useAbility(std::size_t index, Field& field, std::optional<std::pair<int, int>> target = std::nullopt);
	std::size_t getAbilityCount() const;
	const Ability* getAbility(std::size_t index) const;
	bool hasAbility(const std::string& name) const;
	// Улучшает способность; false, если улучшать нельзя.
	bool upgradeAbility(std::size_t index);

	void addStatus(std::unique_ptr<Status> status);
	std::size_t getStatusCount() const;
	const Status& getStatus(std::size_t index) const;

	// Забирает одно ожидающее награду повышение ранга. Награду выбирает игрок, а не робот.
	bool takePendingUpgrade();
	int getPendingUpgradeCount() const;

	// Инвентарь есть только у робота игрока, у вражеских роботов nullptr.
	Inventory* getInventory();
	const Inventory* getInventory() const;

	// Журнал событий ведётся только для игрока: его показывают на экране.
	void recordEvent(const std::string& event);
	std::vector<std::string> takeEvents();

	// Расстояние до клетки: ход в любом из 8 направлений считается за 1.
	int distanceTo(int targetX, int targetY) const;
	bool canSee(int targetX, int targetY) const;
	bool isAlive() const;
	bool isEnemy() const;

	int getHealth() const;
	int getMaxHealth() const;
	int getAttack() const;
	// Атака без учёта статусов; нужна для сохранения.
	int getBaseAttack() const;
	int getPower() const;
	int getMaxPower() const;
	int getXp() const;
	int getXpNextLevel() const;
	int getLevel() const;
	int getSpeed() const;
	int getMovePoints() const;
	int getVisionRange() const;
	int getX() const;
	int getY() const;

private:
	void levelUp();
	int increasedByLevel(int value) const;
	int limit(int value, int maximum) const;
	bool relocate(int newX, int newY, Field& field);

	int currentHealth_;
	int maxHealth_;
	int attack_;
	int currentPower_;
	int maxPower_;
	int currentXp_;
	int xpNextLevel_;
	int level_;
	int speed_;
	int movePoints_;
	int visionRange_;
	bool enemy_;
	int x_;
	int y_;
	int pendingUpgradeCount_;
	StatusSet statuses_;
	std::vector<std::unique_ptr<Ability>> abilities_;
	std::unique_ptr<Inventory> inventory_;
	std::vector<std::string> events_;
};
