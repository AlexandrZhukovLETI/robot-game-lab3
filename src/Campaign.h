#pragma once

#include "ConsoleCommand.h"
#include "Game.h"

#include <random>
#include <stdexcept>
#include <string>
#include <utility>

template<class Levels>
class Campaign {
public:
	Campaign(const std::string& maps, unsigned seed)
		: levels_(maps), random_(seed), game_(nextField(1), 0, seed) {}

	const Game& game() const { return game_; }
	int level() const { return level_; }

	bool choosing() const {
		const Robot& player = game_.field().robot(game_.playerIndex());
		return player.abilityCount() == 0 || player.pendingChoices() > 0;
	}

	std::string act(const ConsoleCommand& command) {
		if (game_.status() != Game::Status::Running) throw std::logic_error("Игра завершена");

		if (choosing()) {
			if (command.kind() != ConsoleCommand::Kind::ChooseAbility) {
				throw std::invalid_argument("Выберите способность");
			}
			const Robot& player = game_.field().robot(game_.playerIndex());
			if (player.abilityCount() == 0) game_.chooseInitialAbility(command.ability());
			else game_.chooseRankAbility(command.ability());
			return "Способность выбрана";
		}

		std::string result;
		switch (command.kind()) {
		case ConsoleCommand::Kind::Move:
			game_.performAction(command.action());
			break;
		case ConsoleCommand::Kind::Ability:
			result = game_.useAbility(command.ability(), command.row(), command.column()) == GameField::AbilityResult::Applied
				? "Способность применена" : "Способность недоступна";
			break;
		case ConsoleCommand::Kind::Item:
			result = game_.useItem(command.item()) ? "Предмет применён" : "Предмет недоступен";
			break;
		default:
			throw std::invalid_argument("Неверное действие");
		}
		if (game_.status() == Game::Status::Victory && !levels_.last(level_)) {
			auto field = nextField(level_ + 1);
			field.transferPlayer(0, game_.field().robot(game_.playerIndex()));
			game_ = Game(std::move(field), 0, random_());
			++level_;
		}
		return result;
	}

private:
	Levels levels_;
	int level_ = 1;
	std::mt19937 random_;
	Game game_;

	GameField nextField(int level) { return levels_.create(level, random_()); }
};
