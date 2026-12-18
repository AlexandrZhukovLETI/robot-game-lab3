#ifndef CONSOLE_COMMAND_H
#define CONSOLE_COMMAND_H
#include "Game.h"
#include <string>
class ConsoleCommand {
public:
	enum class Kind { Move, Ability, ChooseAbility, Item, Inspect, Quit, Save, Load, Invalid };
	bool parse(const std::string& line, bool choosing = false);
	Kind kind() const;
	Game::Action action() const;
	Ability::Kind ability() const;
	Inventory::Item item() const;
	int row() const;
	int column() const;
	const std::string& text() const;
private:
	std::string text_;
	Kind kind_ = Kind::Invalid;
	Game::Action action_ = Game::Action::EndTurn;
	Ability::Kind ability_ = Ability::Kind::Area;
	Inventory::Item item_ = Inventory::Item::Health;
	int row_ = 0;
	int column_ = 0;
};
#endif
