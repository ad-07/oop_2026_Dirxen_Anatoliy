#include "Robot.h"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>

#include "AbilityContext.h"
#include "Field.h"

namespace
{
	constexpr int kInteractionPowerCost = 5;
	constexpr int kInteractionMoveCost = 1;
	constexpr int kPowerRestorePerTurn = 5;
	constexpr int kExperienceForKill = 20;
	constexpr int kLevelUpPercent = 25;
}

Robot::Robot(int maxHealth,
	int attack,
	int maxPower,
	int xpNextLevel,
	int speed,
	int visionRange,
	bool enemy,
	int x,
	int y)
	: currentHealth_(maxHealth),
		maxHealth_(maxHealth),
		attack_(attack),
		currentPower_(maxPower),
		maxPower_(maxPower),
		currentXp_(0),
		xpNextLevel_(xpNextLevel),
		level_(1),
		speed_(speed),
		movePoints_(speed),
		visionRange_(visionRange),
		enemy_(enemy),
		x_(x),
		y_(y),
		pendingUpgradeCount_(0)
{
	if (maxHealth <= 0 || attack < 0 || maxPower <= 0 || xpNextLevel <= 0
		|| speed <= 0 || visionRange <= 0 || x < 0 || y < 0)
	{
		throw std::invalid_argument("Invalid robot parameters");
	}
	if (!enemy)
	{
		inventory_ = std::make_unique<Inventory>();
	}
}

void Robot::setHealth(int health)
{
	currentHealth_ = limit(health, maxHealth_);
}

void Robot::setPower(int power)
{
	currentPower_ = limit(power, maxPower_);
}

void Robot::setXp(int xp)
{
	currentXp_ = std::max(0, xp);
	while (currentXp_ >= xpNextLevel_)
	{
		currentXp_ -= xpNextLevel_;
		levelUp();
	}
}

void Robot::takeDamage(int damage)
{
	if (damage < 0)
	{
		throw std::invalid_argument("Damage cannot be negative");
	}
	setHealth(currentHealth_ - statuses_.absorbDamage(damage));
}

void Robot::heal(int amount)
{
	if (amount < 0)
	{
		throw std::invalid_argument("Heal amount cannot be negative");
	}
	if (isAlive())
	{
		setHealth(currentHealth_ + amount);
	}
}

void Robot::gainExperience(int amount)
{
	if (amount > 0)
	{
		setXp(currentXp_ + amount);
	}
}

void Robot::attack(Robot& target, int damage)
{
	target.takeDamage(damage);
	if (!target.isAlive())
	{
		gainExperience(kExperienceForKill);
	}
}

bool Robot::interact(Robot& other)
{
	if (&other == this || !isAlive() || currentPower_ < kInteractionPowerCost)
	{
		return false;
	}
	setPower(currentPower_ - kInteractionPowerCost);

	if (!isHostileTo(other))
	{
		other.heal(getAttack());
		return true;
	}

	attack(other, getAttack());
	return true;
}

bool Robot::isHostileTo(const Robot& other) const
{
	return enemy_ != other.enemy_;
}

bool Robot::canTarget(const Robot& other) const
{
	return other.isAlive() && isHostileTo(other);
}

Robot::MoveResult Robot::move(int dx, int dy, Field& field)
{
	if (std::abs(dx) + std::abs(dy) != 1)
	{
		throw std::invalid_argument("Robot can move only to a neighbouring cell");
	}
	const int targetX = x_ + dx;
	const int targetY = y_ + dy;
	if (!field.isWalkable(targetX, targetY))
	{
		return MoveResult::kBlocked;
	}

	Robot* other = field.getRobot(targetX, targetY);
	if (other != nullptr)
	{
		if (movePoints_ < kInteractionMoveCost)
		{
			return MoveResult::kNoMovePoints;
		}
		if (!interact(*other))
		{
			return MoveResult::kNoPower;
		}
		movePoints_ -= kInteractionMoveCost;
		return MoveResult::kInteracted;
	}

	if (statuses_.isMovementBlocked())
	{
		return MoveResult::kSlowed;
	}
	const int cost = field.getCell(targetX, targetY).getMoveCost();
	if (movePoints_ < cost)
	{
		return MoveResult::kNoMovePoints;
	}
	if (!relocate(targetX, targetY, field))
	{
		return MoveResult::kBlocked;
	}
	movePoints_ -= cost;
	return MoveResult::kMoved;
}

bool Robot::teleportTo(int targetX, int targetY, Field& field)
{
	return relocate(targetX, targetY, field);
}

void Robot::endTurn()
{
	const int periodicDamage = statuses_.advanceTurn();
	if (periodicDamage > 0)
	{
		recordEvent("Периодический урон от статусов: " + std::to_string(periodicDamage));
		takeDamage(periodicDamage);
	}
	setPower(currentPower_ + kPowerRestorePerTurn);
	movePoints_ = speed_;
}

void Robot::raiseLevelTo(int level)
{
	while (level_ < level)
	{
		levelUp();
	}
}

void Robot::startNextLevel(bool keepStatuses, int startX, int startY)
{
	if (startX < 0 || startY < 0)
	{
		throw std::invalid_argument("Invalid start position");
	}
	currentPower_ = maxPower_;
	movePoints_ = speed_;
	if (!keepStatuses)
	{
		statuses_.clear();
	}
	x_ = startX;
	y_ = startY;
}

void Robot::restoreProgress(int level, int movePoints, int pendingUpgradeCount)
{
	if (level < 1 || movePoints < 0 || movePoints > speed_ || pendingUpgradeCount < 0)
	{
		throw std::invalid_argument("Invalid robot progress");
	}
	level_ = level;
	movePoints_ = movePoints;
	pendingUpgradeCount_ = pendingUpgradeCount;
}

void Robot::addAbility(std::unique_ptr<Ability> ability)
{
	if (ability == nullptr)
	{
		throw std::invalid_argument("Invalid ability");
	}
	abilities_.push_back(std::move(ability));
}

Robot::UseResult Robot::useAbility(std::size_t index, Field& field, std::optional<std::pair<int, int>> target)
{
	if (index >= abilities_.size())
	{
		return UseResult::kNoSuchAbility;
	}
	Ability& ability = *abilities_[index];
	const int cost = ability.getCost();
	if (currentPower_ < cost)
	{
		return UseResult::kNoPower;
	}
	if (statuses_.tryBlockAbility())
	{
		return UseResult::kOverloaded;
	}
	AbilityContext context(*this, field, target);
	if (!ability.use(context))
	{
		return UseResult::kFailed;
	}
	setPower(currentPower_ - cost);
	return UseResult::kUsed;
}

std::size_t Robot::getAbilityCount() const
{
	return abilities_.size();
}

const Ability* Robot::getAbility(std::size_t index) const
{
	if (index >= abilities_.size())
	{
		throw std::out_of_range("Ability index out of range");
	}
	return abilities_[index].get();
}

bool Robot::hasAbility(const std::string& name) const
{
	return std::any_of(abilities_.begin(), abilities_.end(),
		[&name](const std::unique_ptr<Ability>& ability) { return ability->getName() == name; });
}

bool Robot::upgradeAbility(std::size_t index)
{
	if (index >= abilities_.size() || !abilities_[index]->canUpgrade())
	{
		return false;
	}
	abilities_[index]->upgrade();
	return true;
}

void Robot::addStatus(std::unique_ptr<Status> status)
{
	if (status == nullptr)
	{
		throw std::invalid_argument("Status cannot be null");
	}
	const std::string description = status->getDescription();
	if (statuses_.add(std::move(status), *this))
	{
		recordEvent("Получен статус: " + description);
	}
}

std::size_t Robot::getStatusCount() const
{
	return statuses_.getCount();
}

const Status& Robot::getStatus(std::size_t index) const
{
	return statuses_.get(index);
}

bool Robot::takePendingUpgrade()
{
	if (pendingUpgradeCount_ == 0)
	{
		return false;
	}
	--pendingUpgradeCount_;
	return true;
}

int Robot::getPendingUpgradeCount() const
{
	return pendingUpgradeCount_;
}

Inventory* Robot::getInventory()
{
	return inventory_.get();
}

const Inventory* Robot::getInventory() const
{
	return inventory_.get();
}

void Robot::recordEvent(const std::string& event)
{
	if (!enemy_)
	{
		events_.push_back(event);
	}
}

std::vector<std::string> Robot::takeEvents()
{
	std::vector<std::string> takenEvents;
	takenEvents.swap(events_);
	return takenEvents;
}

int Robot::distanceTo(int targetX, int targetY) const
{
	return std::max(std::abs(x_ - targetX), std::abs(y_ - targetY));
}

bool Robot::canSee(int targetX, int targetY) const
{
	return distanceTo(targetX, targetY) <= visionRange_;
}

bool Robot::isAlive() const
{
	return currentHealth_ > 0;
}

bool Robot::isEnemy() const
{
	return enemy_;
}

int Robot::getHealth() const
{
	return currentHealth_;
}

int Robot::getMaxHealth() const
{
	return maxHealth_;
}

int Robot::getAttack() const
{
	return statuses_.modifyAttack(attack_);
}

int Robot::getBaseAttack() const
{
	return attack_;
}

int Robot::getPower() const
{
	return currentPower_;
}

int Robot::getMaxPower() const
{
	return maxPower_;
}

int Robot::getXp() const
{
	return currentXp_;
}

int Robot::getXpNextLevel() const
{
	return xpNextLevel_;
}

int Robot::getLevel() const
{
	return level_;
}

int Robot::getSpeed() const
{
	return speed_;
}

int Robot::getMovePoints() const
{
	return movePoints_;
}

int Robot::getVisionRange() const
{
	return visionRange_;
}

int Robot::getX() const
{
	return x_;
}

int Robot::getY() const
{
	return y_;
}

void Robot::levelUp()
{
	++level_;
	attack_ = increasedByLevel(attack_);
	xpNextLevel_ = increasedByLevel(xpNextLevel_);
	maxHealth_ = increasedByLevel(maxHealth_);
	currentHealth_ = maxHealth_;
	maxPower_ = increasedByLevel(maxPower_);
	currentPower_ = maxPower_;
	if (!enemy_)
	{
		++pendingUpgradeCount_;
	}
}

int Robot::increasedByLevel(int value) const
{
	return value + std::max(1, value * kLevelUpPercent / 100);
}

int Robot::limit(int value, int maximum) const
{
	return std::clamp(value, 0, maximum);
}

bool Robot::relocate(int newX, int newY, Field& field)
{
	if (!field.moveRobot(*this, newX, newY))
	{
		return false;
	}
	x_ = newX;
	y_ = newY;
	field.applyCellStatuses(*this);
	return true;
}
