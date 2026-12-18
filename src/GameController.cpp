#include "GameController.h"
#include "ConsoleCommand.h"
#include <exception>

#include <sstream>
#include <string>
#include <utility>

GameController::GameController(std::istream& input, std::ostream& output, Game game)
	: game_(std::move(game)), input_(input), output_(output), renderer_(output) {}

bool GameController::selectAbility(bool initial) {
	while (true) {
		renderer_.showAbilities(game_);
		output_ << (initial ? "Выберите начальную способность [1-4, q - выход]: " : "Новый ранг: выберите новую способность или улучшите имеющуюся [1-4, q - выход]: ");
		std::string line;
		if (!std::getline(input_, line)) return false;
		std::istringstream parser(line);
		std::string value, extra;
		if (!(parser >> value) || (parser >> extra)) continue;
		if (value == "q" || value == "Q") return false;
		if (value.size() != 1 || value[0] < '1' || value[0] > '4') {
			output_ << "Введите число от 1 до 4.\n";
			continue;
		}
		try {
			const auto kind = static_cast<Ability::Kind>(value[0] - '1');
			if (initial) game_.chooseInitialAbility(kind); else game_.chooseRankAbility(kind);
			return true;
		} catch (const std::exception& error) { output_ << "Выбор недоступен: " << error.what() << '\n'; }
	}
}
void GameController::run() {
	if (game_.status() == Game::Status::Running && game_.field().robot(game_.playerIndex()).abilityCount() == 0 && !selectAbility(true)) { renderer_.showResult(game_.status()); return; }
	renderer_.render(game_);
	while (game_.status() == Game::Status::Running) {
		while (game_.field().robot(game_.playerIndex()).pendingChoices() > 0) {
			if (!selectAbility(false)) { renderer_.showResult(game_.status()); return; }
		}
		output_ << "Команда [w/a/s/d, e, 1/2/3/4, h/n/b, i, q]: " << std::flush;
		std::string line;
		if (!std::getline(input_, line)) break;
		ConsoleCommand command;
		if (!command.parse(line)) { output_ << "Неверная команда. Для 2 и 4 укажите строку и столбец, например: 2 7 3.\n"; continue; }
		if (command.kind() == ConsoleCommand::Kind::Quit) break;
		const int previousTurn = game_.turn();
		switch (command.kind()) {
		case ConsoleCommand::Kind::Move: renderer_.showEvent(game_.performAction(command.action())); break;
		case ConsoleCommand::Kind::Ability: renderer_.showAbilityResult(game_.useAbility(command.ability(), command.row(), command.column())); break;
		case ConsoleCommand::Kind::Item: output_ << (game_.useItem(command.item()) ? "Предмет использован.\n" : "Такого предмета нет.\n"); break;
		default: break;
		}
		if (game_.turn() != previousTurn && game_.status() == Game::Status::Running) renderer_.showTurnStarted(game_);
		renderer_.render(game_);
	}
	while (game_.field().robot(game_.playerIndex()).isAlive() && game_.field().robot(game_.playerIndex()).pendingChoices() > 0) {
		if (!selectAbility(false)) break;
	}
	renderer_.showResult(game_.status());
}
