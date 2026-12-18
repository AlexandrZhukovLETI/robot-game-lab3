#include "ConsoleRenderer.h"
#include <iomanip>
#include "Lab2Rules.h"

ConsoleRenderer::ConsoleRenderer(std::ostream& output, bool showDefaultKeys)
	: output_(output), showDefaultKeys_(showDefaultKeys) {}

std::string ConsoleRenderer::symbol(const Game& game, int row, int column) const {
	const GameField& field = game.field();
	if (!game.visibility().isVisible(row, column)) {
		if (game.visibility().isKnownFactory(row, column)) {
			return "F";
		}
		if (game.visibility().isKnownWall(row, column)) return "#";
		const int knownCost = game.visibility().knownMovementCost(row, column);
		return knownCost > 1 ? std::to_string(knownCost) : "?";
	}
	if (field.factoryAt(row, column) != -1) {
		return "F";
	}
	if (!field.cell(row, column).isPassable()) {
		return "#";
	}
	const int occupant = field.robotAt(row, column);
	if (occupant == -1) {
		const int cost = field.cell(row, column).movementCost();
		const std::string terrain = cost == GameRules::minimumMovementCost ? "." : std::to_string(cost);
		return field.cell(row, column).statusCount() > 0 ? terrain + "*" : terrain;
	}
	const auto index = static_cast<std::size_t>(occupant);
	if (index == game.playerIndex()) {
		return "P";
	}
	return field.robot(index).team() == field.robot(game.playerIndex()).team() ? "A" : "E";
}

void ConsoleRenderer::render(const Game& game) {
	output_ << "\nЗавершено ходов: " << game.turn()
		<< " | Остаток перемещения: " << game.remainingMovement()
		<< '/' << game.field().robot(game.playerIndex()).speed()
		<< "\nP — игрок, A — союзник, E — враг, F — завод, # — стена, ? — неизвестно\n"
		<< ". — стоимость " << GameRules::minimumMovementCost << ", число — стоимость входа в клетку\n";
	output_ << "* после символа клетки - статус (например, 3*); координаты: строка, столбец с нуля.\n   ";
	for (int column = 0; column < game.field().width(); ++column) output_ << std::setw(3) << column;
	output_ << '\n';
	for (int row = 0; row < game.field().height(); ++row) {
		output_ << std::setw(3) << row;
		for (int column = 0; column < game.field().width(); ++column) {
			output_ << std::setw(2)
				<< symbol(game, row, column) << ' ';
		}
		output_ << '\n';
	}
	for (std::size_t index = 0; index < game.field().robotCount(); ++index) {
		const Robot& robot = game.field().robot(index);
		const auto position = game.field().position(index);
		if (index != game.playerIndex() && (!robot.isAlive() ||
			!game.visibility().isVisible(position.first, position.second))) {
			continue;
		}
		output_ << (index == game.playerIndex() ? "Игрок" : robot.team() == Robot::Team::Player ? "Союзник" : "Враг")
			<< " [" << position.first << ',' << position.second << "]: HP " << robot.health() << '/'
			<< robot.maximumHealth() << ", энергия " << robot.energy() << '/' << robot.maximumEnergy()
			<< ", атака " << robot.attack() << ", скорость " << robot.speed()
			<< ", обзор " << robot.visionRadius() << ", ранг " << robot.rank() << ", опыт " << robot.experience();
		output_ << '/' << robot.experienceToNextRank();
		output_ << (robot.isAlive() ? "\n" : " (уничтожен)\n");
		const char* names[] = {"замедление", "перегрузка", "горение", "щит", "предмет", "усиление атаки"};
		for (int type = 0; type < 6; ++type) {
			const int value = robot.statusValue(static_cast<StatusEffect::Kind>(type));
			if (value > 0) output_ << "  " << names[type] << ": " << value << '\n';
		}
	}
	showAbilities(game);
	const Robot& player = game.field().robot(game.playerIndex());
	output_ << "Инвентарь: " << (showDefaultKeys_ ? "h - " : "") << "здоровье (" << player.itemCount(Inventory::Item::Health)
		<< "), " << (showDefaultKeys_ ? "n - " : "") << "энергия (" << player.itemCount(Inventory::Item::Energy)
		<< "), " << (showDefaultKeys_ ? "b - " : "") << "атака на " << Lab2Rules::attackTurns << " хода (" << player.itemCount(Inventory::Item::Attack) << ").\n";
}

void ConsoleRenderer::showEvent(Game::Event event) {
	switch (event) {
	case Game::Event::NotEnoughMovement: output_ << "Не хватает перемещения для этой клетки. Ход завершён.\n"; break;
	case Game::Event::TurnEnded: output_ << "Ход завершён.\n"; break;
	case Game::Event::Moved: output_ << "Робот переместился.\n"; break;
	case Game::Event::Blocked: output_ << "Путь закрыт. Ход завершён.\n"; break;
	case Game::Event::Attacked: output_ << "Враг получил урон.\n"; break;
	case Game::Event::BlockedAttack: output_ << "Атака не уменьшила здоровье врага: урон заблокирован или равен нулю.\n"; break;
	case Game::Event::Killed: output_ << "Враг уничтожен: +" << GameRules::killExperience << " опыта.\n"; break;
	case Game::Event::Healed: output_ << "Союзник получил до " << GameRules::healingAmount << " единиц здоровья.\n"; break;
	case Game::Event::NoEffect: output_ << "Взаимодействие не дало эффекта. Ход завершён.\n"; break;
	}
}

void ConsoleRenderer::showResult(Game::Status status) {
	switch (status) {
	case Game::Status::Victory: output_ << "Победа! Все враги уничтожены.\n"; break;
	case Game::Status::Defeat: output_ << "Поражение: робот игрока уничтожен.\n"; break;
	case Game::Status::Running: output_ << "Игра завершена пользователем.\n"; break;
	}
}

void ConsoleRenderer::showTurnStarted(const Game& game) {
	output_ << "Начался следующий ход. Запас перемещения: " << game.remainingMovement() << ".\n";
}

void ConsoleRenderer::showAbilities(const Game& game) {
	const char* names[] = {"Удар вокруг", "Дальний удар", "Лечение", "Телепортация"};
	const Robot& robot = game.field().robot(game.playerIndex());
	for (int index = 0; index < 4; ++index) {
		if (showDefaultKeys_) output_ << index + 1 << " - ";
		output_ << names[index];
		if (showDefaultKeys_ && (index == 1 || index == 3)) {
			output_ << ": " << index + 1 << " строка столбец";
		}
		const Ability* ability = robot.ability(static_cast<Ability::Kind>(index));
		if (ability) output_ << " [уровень " << ability->level() << ", энергия " << ability->energyCost() << ']';
		else output_ << " [не изучена]";
		output_ << '\n';
	}
}
void ConsoleRenderer::showAbilityResult(GameField::AbilityResult result) {
	switch (result) {
	case GameField::AbilityResult::Applied: output_ << "Способность применена.\n"; break;
	case GameField::AbilityResult::Unknown: output_ << "Способность ещё не изучена.\n"; break;
	case GameField::AbilityResult::InvalidTarget: output_ << "Недопустимая цель: проверьте радиус, клетку и замедление.\n"; break;
	case GameField::AbilityResult::NoEnergy: output_ << "Недостаточно энергии.\n"; break;
	case GameField::AbilityResult::Overloaded: output_ << "Перегрузка снята. Эта попытка не активировала способность и не потратила энергию.\n"; break;
	case GameField::AbilityResult::Inactive: output_ << "Игра завершена.\n"; break;
	}
}
