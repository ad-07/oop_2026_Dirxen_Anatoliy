#include "ChoiceBuilder.h"

#include <memory>

ChoiceBuilder::ChoiceBuilder(const AbilityFactory& abilityFactory)
	: abilityFactory_(abilityFactory)
{
}

Choice ChoiceBuilder::createStartingAbilityChoice(Robot& player) const
{
	Choice choice("Выберите начальную способность:", false);
	for (std::size_t index = 0; index < abilityFactory_.getCount(); ++index)
	{
		choice.add(abilityFactory_.create(index)->getDescription(), [this, &player, index]() {
			std::unique_ptr<Ability> ability = abilityFactory_.create(index);
			const std::string message = "Выбрана способность: " + ability->getName();
			player.addAbility(std::move(ability));
			return message;
		});
	}
	return choice;
}

Choice ChoiceBuilder::createRewardChoice(Robot& player, const RuleSet& rules) const
{
	Choice choice("Повышение ранга! Выберите награду:", false);
	for (std::size_t index = 0; index < abilityFactory_.getCount(); ++index)
	{
		if (player.hasAbility(abilityFactory_.getName(index)))
		{
			continue;
		}
		choice.add("Получить: " + abilityFactory_.create(index)->getDescription(), [this, &player, index]() {
			std::unique_ptr<Ability> ability = abilityFactory_.create(index);
			const std::string message = "Получена способность: " + ability->getName();
			player.addAbility(std::move(ability));
			return message;
		});
	}
	if (rules.isNoUpgrades())
	{
		return choice;
	}
	for (std::size_t index = 0; index < player.getAbilityCount(); ++index)
	{
		if (!player.getAbility(index)->canUpgrade())
		{
			continue;
		}
		choice.add("Улучшить: " + player.getAbility(index)->getUpgradeDescription(), [&player, index]() {
			const std::string message = "Улучшена способность: " + player.getAbility(index)->getName();
			player.upgradeAbility(index);
			return message;
		});
	}
	return choice;
}

Choice ChoiceBuilder::createInventoryChoice(Robot& player) const
{
	Choice choice("Инвентарь:", true);
	const Inventory* inventory = player.getInventory();
	for (std::size_t index = 0; inventory != nullptr && index < inventory->getItemCount(); ++index)
	{
		choice.add(inventory->getItem(index).getName(), [&player, index]() {
			const std::unique_ptr<Item> item = player.getInventory()->takeItem(index);
			item->use(player);
			return "Использован предмет: " + item->getName();
		});
	}
	return choice;
}
