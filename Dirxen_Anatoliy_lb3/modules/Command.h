#pragma once

// Игровая команда: единственное, что передаётся от системы ввода в игру.
struct Command
{
	enum class Type
	{
		kNone,
		kMoveUp,
		kMoveDown,
		kMoveLeft,
		kMoveRight,
		kEndTurn,
		kOpenInventory,
		kNextViewMode,
		kSave,
		kLoad,
		kMenu,
		kConfirm,
		kCancel,
		// Выбор пункта с номером index: способность в игре или пункт меню.
		kChoose
	};

	Type type = Type::kNone;
	int index = 0;

	bool operator==(const Command& other) const
	{
		return type == other.type && index == other.index;
	}
};
