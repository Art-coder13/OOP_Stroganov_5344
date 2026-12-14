#ifndef GAME_COMMAND_H
#define GAME_COMMAND_H

struct GameCommand {
	enum class Type {
		Up,
		Down,
		Left,
		Right,
		Wait,
		Help,
		Quit,
		Ability,
		Item,
		View,
		Save,
		Load,
		Menu,
		Invalid
	};
	Type type = Type::Invalid;
};

#endif