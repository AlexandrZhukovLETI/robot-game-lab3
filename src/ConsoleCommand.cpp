#include "ConsoleCommand.h"
#include <sstream>
#include <cctype>
bool ConsoleCommand::parse(const std::string& line, bool choosing) {
	kind_ = Kind::Invalid;
	text_.clear();
	row_ = 0;
	column_ = 0;
	std::istringstream input(line);
	std::string token, extra;
	if (!(input >> token) || token.size() != 1) return false;
	const char command = static_cast<char>(std::tolower(static_cast<unsigned char>(token[0])));
	switch (command) {
	case 'w': action_ = Game::Action::Up; kind_ = Kind::Move; break;
	case 's': action_ = Game::Action::Down; kind_ = Kind::Move; break;
	case 'a': action_ = Game::Action::Left; kind_ = Kind::Move; break;
	case 'd': action_ = Game::Action::Right; kind_ = Kind::Move; break;
	case 'e': action_ = Game::Action::EndTurn; kind_ = Kind::Move; break;
	case 'k': kind_ = Kind::Save; break;
	case 'l': kind_ = Kind::Load; break;
	case 'q': kind_ = Kind::Quit; break;
	case 'i': kind_ = Kind::Inspect; break;
	case '1': case '2': case '3': case '4':
		ability_ = static_cast<Ability::Kind>(command - '1');
		kind_ = choosing ? Kind::ChooseAbility : Kind::Ability;
		if (!choosing && (command == '2' || command == '4') && !(input >> row_ >> column_)) {
			kind_ = Kind::Invalid;
		}
		break;
	case 'h': item_ = Inventory::Item::Health; kind_ = Kind::Item; break;
	case 'n': item_ = Inventory::Item::Energy; kind_ = Kind::Item; break;
	case 'b': item_ = Inventory::Item::Attack; kind_ = Kind::Item; break;
	default: break;
	}
	if (input >> extra) kind_ = Kind::Invalid;
	if (kind_ == Kind::Invalid) return false;
	text_ = command;
	if (kind_ == Kind::Ability && (command == '2' || command == '4')) {
		text_ += " " + std::to_string(row_) + " " + std::to_string(column_);
	}
	return true;
}
ConsoleCommand::Kind ConsoleCommand::kind() const { return kind_; }
Game::Action ConsoleCommand::action() const { return action_; }
Ability::Kind ConsoleCommand::ability() const { return ability_; }
Inventory::Item ConsoleCommand::item() const { return item_; }
int ConsoleCommand::row() const { return row_; }
int ConsoleCommand::column() const { return column_; }
const std::string& ConsoleCommand::text() const { return text_; }
