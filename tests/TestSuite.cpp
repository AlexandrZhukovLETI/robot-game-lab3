#include "TestSuite.h"
#include "MovementAudit.h"
#include "Lab2Tests.h"

#include "ConsoleRenderer.h"
#include "ConsoleCommand.h"
#include "Game.h"
#include "GameController.h"
#include "GameField.h"
#include "Robot.h"
#include "RobotFactory.h"
#include "VisibilityMap.h"
#include "LevelFactory.h"

#include <climits>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

void TestSuite::check(bool condition) {
	++checks_;
	if (!condition) {
		throw std::runtime_error("Failed check " + std::to_string(checks_));
	}
}

void TestSuite::testRobot() {
	Robot configurable(Robot::Team::Player);
	configurable.setHealth(80);
	configurable.setMaximumHealth(60);
	check(configurable.health() == 60 && configurable.maximumHealth() == 60);
	configurable.setAttack(20);
	check(configurable.attack() == 20);
	configurable.setMaximumEnergy(5);
	check(configurable.energy() == 5 && configurable.maximumEnergy() == 5);
	configurable.setExperienceToNextRank(20);
	configurable.gainExperience(25);
	check(configurable.rank() == 2 && configurable.experience() == 5);
	bool invalidThreshold = false;
	try {
		configurable.setExperienceToNextRank(5);
	} catch (const std::invalid_argument&) {
		invalidThreshold = true;
	}
	check(invalidThreshold && configurable.experienceToNextRank() == 20);
	Robot player(Robot::Team::Player);
	check(player.speed() == 4 && player.visionRadius() == 3);
	bool invalidSpeed = false;
	try {
		player.setSpeed(0);
	} catch (const std::invalid_argument&) {
		invalidSpeed = true;
	}
	check(invalidSpeed && player.speed() == 4);
	bool invalidVision = false;
	try {
		player.setVisionRadius(-1);
	} catch (const std::invalid_argument&) {
		invalidVision = true;
	}
	check(invalidVision && player.visionRadius() == 3);
	Robot ally(Robot::Team::Player);
	Robot enemy(Robot::Team::Enemy);
	ally.takeDamage(50);
	player.setEnergy(0);
	check(player.interact(ally) == Robot::Interaction::Heal);
	check(ally.health() == 65 && player.energy() == 0);
	check(player.interact(enemy) == Robot::Interaction::Attack);
	check(enemy.health() == 86 && player.energy() == 0);
	player.restoreEnergy(2);
	check(player.energy() == 2);
	player.restoreEnergy(INT_MAX);
	check(player.energy() == player.maximumEnergy());
	player.setEnergy(5);
	check(player.interact(enemy) == Robot::Interaction::Attack);
	check(enemy.health() == 72 && player.energy() == 5);
	bool rejected = false;
	try {
		player.setEnergy(-1);
	} catch (const std::invalid_argument&) {
		rejected = true;
	}
	check(rejected && player.energy() == 5);
	rejected = false;
	try {
		player.setEnergy(player.maximumEnergy() + 1);
	} catch (const std::invalid_argument&) {
		rejected = true;
	}
	check(rejected && player.energy() == 5);
	enemy.takeDamage(70);
	check(player.interact(enemy) == Robot::Interaction::Kill);
	check(player.experience() == 25 && enemy.health() == 0);
	enemy.heal(INT_MAX);
	check(!enemy.isAlive());
	player.gainExperience(30);
	check(player.rank() == 2 && player.experience() == 5 && player.experienceToNextRank() == 50);
	check(player.maximumHealth() == 120 && player.attack() == 17 && player.maximumEnergy() == 12);
	player.gainExperience(195);
	check(player.rank() == 6 && player.experience() == 0);
	rejected = false;
	try {
		player.takeDamage(-1);
	} catch (const std::invalid_argument&) {
		rejected = true;
	}
	check(rejected && player.health() > 0);
	player.gainExperience(5000);
	check(player.rank() == 106 && player.experienceToNextRank() == 50);
	player.gainExperience(INT_MAX);
	check(player.experience() == INT_MAX % 50);
	player.gainExperience(INT_MAX);
	const int previousRank = player.rank();
	const int previousExperience = player.experience();
	rejected = false;
	try {
		player.gainExperience(INT_MAX);
	} catch (const std::overflow_error&) {
		rejected = true;
	}
	check(rejected && player.rank() == previousRank && player.experience() == previousExperience);
	player.takeDamage(INT_MAX);
	check(!player.isAlive());
	check(player.interact(ally) == Robot::Interaction::None);
}

void TestSuite::testField() {
	bool rejected = false;
	try {
		GameField invalid(4, 30);
	} catch (const std::invalid_argument&) {
		rejected = true;
	}
	check(rejected);
	rejected = false;
	try {
		GameField invalid(5, 31);
	} catch (const std::invalid_argument&) {
		rejected = true;
	}
	check(rejected);
	GameField field(5, 5);
	field.setMovementCost(4, 3, 3);
	check(field.cell(4, 3).movementCost() == 3);
	field.setPassable(4, 3, false);
	field.setPassable(4, 3, true);
	check(field.cell(4, 3).movementCost() == 3);
	rejected = false;
	try {
		field.setMovementCost(4, 3, 0);
	} catch (const std::invalid_argument&) {
		rejected = true;
	}
	check(rejected && field.cell(4, 3).movementCost() == 3);
	field.setPassable(0, 1, false);
	const auto player = field.addRobot(Robot(Robot::Team::Player), 0, 0);
	int budget = field.robot(player).speed();
	check(!field.moveRobot(player, -1, 0, budget));
	check(!field.moveRobot(player, 0, 1, budget));
	check(!field.moveRobot(player, 2, 0, budget));
	check(field.moveRobot(player, 1, 0, budget));
	Robot reserve(Robot::Team::Player);
	reserve.setEnergy(0);
	const auto reserveIndex = field.addRobot(reserve, 4, 4);
	field.restoreRobotEnergy(reserveIndex, 2);
	check(field.robot(reserveIndex).energy() == 2);
	Robot enemy(Robot::Team::Enemy);
	enemy.takeDamage(99);
	const auto target = field.addRobot(enemy, 1, 1);
	check(!field.moveRobot(player, 1, 1, budget));
	rejected = false;
	try {
		field.setPassable(1, 0, false);
	} catch (const std::logic_error&) {
		rejected = true;
	}
	check(rejected);
	rejected = false;
	try {
		field.addRobot(enemy, 0, 1);
	} catch (const std::invalid_argument&) {
		rejected = true;
	}
	check(rejected);
	check(field.interactRobots(player, target) == Robot::Interaction::Kill);
	check(field.robotAt(1, 1) == -1);
	check(field.moveRobot(player, 1, 1, budget));
	check(field.robotAt(1, 1) == static_cast<int>(player));
}

void TestSuite::testGame() {
	GameField field(7, 7);
	Robot player(Robot::Team::Player);
	player.setEnergy(0);
	field.addRobot(player, 3, 1);
	Robot enemy(Robot::Team::Enemy);
	enemy.setEnergy(0);
	field.addRobot(enemy, 6, 6);
	field.setPassable(5, 6, false);
	field.setPassable(6, 5, false);
	field.setMovementCost(3, 2, 2);
	field.setMovementCost(3, 3, 3);
	Game game(field, 0);
	check(game.remainingMovement() == 4 && game.turn() == 0);
	check(game.performAction(Game::Action::Right) == Game::Event::Moved);
	check(game.remainingMovement() == 2 && game.turn() == 0);
	check(game.field().robot(0).energy() == 0);
	check(game.performAction(Game::Action::Right) == Game::Event::NotEnoughMovement);
	check(game.turn() == 1 && game.remainingMovement() == 4);
	check(game.field().position(0) == std::make_pair(3, 2));
	check(game.field().robot(0).energy() == 2 && game.field().robot(1).energy() == 2);
	check(game.field().position(1) == std::make_pair(6, 6));
	game.performAction(Game::Action::Up);
	game.performAction(Game::Action::Left);
	game.performAction(Game::Action::Down);
	check(game.turn() == 1 && game.remainingMovement() == 1);
	game.performAction(Game::Action::Up);
	check(game.turn() == 2 && game.remainingMovement() == 4);
	check(game.field().robot(0).energy() == 4);
	check(game.performAction(Game::Action::EndTurn) == Game::Event::TurnEnded);
	check(game.turn() == 3 && game.field().robot(0).energy() == 6);

	GameField battle(5, 5);
	battle.addRobot(player, 2, 2);
	Robot weakEnemy(Robot::Team::Enemy);
	weakEnemy.takeDamage(99);
	battle.addRobot(weakEnemy, 2, 3);
	Game victory(battle, 0);
	check(victory.performAction(Game::Action::Right) == Game::Event::Killed);
	check(victory.status() == Game::Status::Victory && victory.turn() == 1);
	check(victory.field().position(0) == std::make_pair(2, 2));
	check(victory.field().robot(0).energy() == 2 && victory.field().robot(0).experience() == 25);
	bool rejected = false;
	try {
		victory.performAction(Game::Action::EndTurn);
	} catch (const std::logic_error&) {
		rejected = true;
	}
	check(rejected);

	GameField danger(5, 5);
	Robot weakPlayer(Robot::Team::Player);
	weakPlayer.takeDamage(99);
	danger.addRobot(weakPlayer, 2, 2);
	danger.addRobot(enemy, 2, 3);
	bool defeated = false;
	for (unsigned int seed = 0; seed < 1000 && !defeated; ++seed) {
		Game attempt(danger, 0, seed);
		attempt.performAction(Game::Action::EndTurn);
		defeated = attempt.status() == Game::Status::Defeat;
	}
	check(defeated);

	GameField friendly(7, 7);
	friendly.addRobot(player, 1, 1);
	Robot ally(Robot::Team::Player);
	ally.takeDamage(40);
	ally.setEnergy(0);
	friendly.addRobot(ally, 1, 2);
	friendly.addRobot(enemy, 6, 6);
	Game healing(friendly, 0);
	check(healing.performAction(Game::Action::Right) == Game::Event::Healed);
	check(healing.field().robot(1).health() == 75 && healing.turn() == 1);
	check(healing.field().robot(0).energy() == 2 && healing.field().robot(1).energy() == 2);
	check(healing.field().position(0) == std::make_pair(1, 1));

	GameField blockedField(5, 5);
	blockedField.addRobot(player, 0, 0);
	blockedField.addRobot(enemy, 4, 4);
	blockedField.setPassable(0, 1, false);
	Game blocked(blockedField, 0);
	check(blocked.performAction(Game::Action::Up) == Game::Event::Blocked);
	check(blocked.performAction(Game::Action::Right) == Game::Event::Blocked);
	check(blocked.turn() == 2 && blocked.remainingMovement() == 4);
}

void TestSuite::testVisibility() {
	GameField field(7, 7);
	Robot player(Robot::Team::Player);
	player.setVisionRadius(1);
	field.addRobot(player, 3, 1);
	field.addRobot(Robot(Robot::Team::Enemy), 6, 6);
	field.setPassable(3, 2, false);
	field.setPassable(0, 6, false);
	Game game(field, 0);
	check(game.visibility().isVisible(3, 1));
	check(game.visibility().isVisible(3, 2));
	check(!game.visibility().isVisible(2, 2));
	check(game.visibility().isKnownWall(3, 2));
	check(!game.visibility().isKnownWall(0, 6));
	game.performAction(Game::Action::Up);
	check(!game.visibility().isVisible(3, 2) && game.visibility().isKnownWall(3, 2));
	check(!game.visibility().isVisible(3, 0));
	std::ostringstream output;
	ConsoleRenderer renderer(output);
	renderer.render(game);
	check(output.str().find("Враг [") == std::string::npos);
	check(output.str().find("?") != std::string::npos);
	check(output.str().find("?  .  #  ?  ?  ?  ?") != std::string::npos);

	GameField first(7, 7);
	first.addRobot(player, 0, 0);
	first.addRobot(Robot(Robot::Team::Enemy), 6, 6);
	GameField second(7, 7);
	second.addRobot(player, 0, 0);
	second.addRobot(Robot(Robot::Team::Enemy), 5, 6);
	second.setPassable(6, 6, false);
	second.setMovementCost(6, 5, 9);
	Game firstGame(first, 0);
	Game secondGame(second, 0);
	std::ostringstream firstOutput;
	std::ostringstream secondOutput;
	ConsoleRenderer firstRenderer(firstOutput);
	ConsoleRenderer secondRenderer(secondOutput);
	firstRenderer.render(firstGame);
	secondRenderer.render(secondGame);
	check(firstOutput.str() == secondOutput.str());

	GameField reveal(7, 7);
	player.setVisionRadius(2);
	reveal.addRobot(player, 3, 0);
	reveal.addRobot(Robot(Robot::Team::Enemy), 3, 3);
	Game revealGame(reveal, 0);
	check(!revealGame.visibility().isVisible(3, 3));
	revealGame.performAction(Game::Action::Right);
	check(revealGame.visibility().isVisible(3, 3));
	std::ostringstream visibleOutput;
	ConsoleRenderer visibleRenderer(visibleOutput);
	visibleRenderer.render(revealGame);
	check(visibleOutput.str().find("Враг [3,3]") != std::string::npos);
	revealGame.performAction(Game::Action::Left);
	std::ostringstream hiddenOutput;
	ConsoleRenderer hiddenRenderer(hiddenOutput);
	hiddenRenderer.render(revealGame);
	check(hiddenOutput.str().find("Враг [") == std::string::npos);
}

void TestSuite::testComputer() {
	GameField firstField(5, 5);
	firstField.addRobot(Robot(Robot::Team::Player), 4, 4);
	firstField.addRobot(Robot(Robot::Team::Enemy), 2, 2);
	Game first(firstField, 0, 123);
	GameField secondField(5, 5);
	secondField.addRobot(Robot(Robot::Team::Player), 4, 4);
	secondField.addRobot(Robot(Robot::Team::Enemy), 2, 2);
	Game second(secondField, 0, 123);
	for (int turn = 0; turn < 10; ++turn) {
		first.performAction(Game::Action::EndTurn);
		second.performAction(Game::Action::EndTurn);
		check(first.field().position(1) == second.field().position(1));
		const auto position = first.field().position(1);
		check(position.first >= 0 && position.first < 5);
		check(position.second >= 0 && position.second < 5);
	}
}

void TestSuite::testInput() {
	ConsoleCommand command;
	check(!command.parse(""));
	check(!command.parse("wrong"));
	check(!command.parse("w d"));
	check(command.parse(" D ") && command.action() == Game::Action::Right);
	check(command.parse("w") && command.action() == Game::Action::Up);
	check(command.parse("e") && command.action() == Game::Action::EndTurn);
	check(command.parse("q") && command.kind() == ConsoleCommand::Kind::Quit);
}

void TestSuite::testController() {
	GameField field(5, 5);
	Robot player(Robot::Team::Player);
	player.gainExperience(25);
	field.addRobot(player, 2, 2);
	Robot enemy(Robot::Team::Enemy);
	enemy.setHealth(1);
	field.addRobot(enemy, 2, 3);
	std::istringstream input("1\nd\n");
	std::ostringstream output;
	GameController controller(input, output, Game(field, 0, 7));
	controller.run();
	check(output.str().find("Победа! Все враги уничтожены.") != std::string::npos);
	check(output.str().find("ранг 2") != std::string::npos);
	std::istringstream quit("wrong\nq\n");
	std::ostringstream quitOutput;
	GameController quitController(quit, quitOutput, Game(LevelFactory().create(), 0, 7));
	quitController.run();
	check(quitOutput.str().find("Игра завершена пользователем.") != std::string::npos);
	std::istringstream empty;
	std::ostringstream emptyOutput;
	GameController eofController(empty, emptyOutput, Game(LevelFactory().create(), 0, 7));
	eofController.run();
	check(emptyOutput.str().find("Игра завершена пользователем.") != std::string::npos);
}

void TestSuite::testFactories() {
	Robot enemy(Robot::Team::Enemy);
	enemy.setHealth(1);
	bool rejected = false;
	try {
		RobotFactory invalid(1, 1, 0, enemy);
	} catch (const std::invalid_argument&) {
		rejected = true;
	}
	check(rejected);
	RobotFactory factory(1, 1, 2, enemy);
	check(factory.spawnInterval() == 2 && factory.occupies(2, 2) && !factory.occupies(3, 2));
	check(!factory.advanceTurn());
	check(factory.advanceTurn());
	check(!factory.advanceTurn());

	GameField field(5, 5);
	field.addRobot(Robot(Robot::Team::Player), 0, 0);
	field.addFactory(RobotFactory(1, 1, 2, enemy));
	check(field.factoryCount() == 1);
	check(field.factoryAt(1, 1) == 0 && field.factoryAt(2, 2) == 0);
	check(!field.cell(1, 1).isPassable() && !field.cell(1, 2).isPassable() &&
		!field.cell(2, 1).isPassable() && !field.cell(2, 2).isPassable());
	rejected = false;
	try {
		field.addFactory(RobotFactory(4, 4, 2, enemy));
	} catch (const std::invalid_argument&) {
		rejected = true;
	}
	check(rejected && field.factoryCount() == 1);
	rejected = false;
	try {
		field.addFactory(RobotFactory(2, 2, 2, enemy));
	} catch (const std::invalid_argument&) {
		rejected = true;
	}
	check(rejected && field.cell(3, 3).isPassable());
	rejected = false;
	try {
		field.setPassable(1, 1, true);
	} catch (const std::logic_error&) {
		rejected = true;
	}
	check(rejected && !field.cell(1, 1).isPassable());
	rejected = false;
	try {
		field.addRobot(enemy, 1, 1);
	} catch (const std::invalid_argument&) {
		rejected = true;
	}
	check(rejected);
	field.advanceFactories();
	check(field.robotCount() == 1);
	field.advanceFactories();
	check(field.robotCount() == 2 && field.robotAt(0, 1) == 1);
	check(field.robot(1).team() == Robot::Team::Enemy);
	for (int cycle = 0; cycle < 40; ++cycle) {
		check(field.interactRobots(0, 1) == Robot::Interaction::Kill);
		field.advanceFactories();
		check(field.robotAt(0, 1) == -1);
		field.advanceFactories();
		check(field.robotAt(0, 1) == 1 && field.robotCount() == 2);
	}

	GameField blocked(5, 5);
	blocked.addFactory(RobotFactory(1, 1, 2, enemy));
	for (const auto& position : blocked.factory(0).adjacentCells()) {
		blocked.setPassable(position.first, position.second, false);
	}
	blocked.advanceFactories();
	blocked.advanceFactories();
	check(blocked.robotCount() == 0);
	blocked.setPassable(0, 1, true);
	blocked.advanceFactories();
	check(blocked.robotCount() == 0);
	blocked.advanceFactories();
	check(blocked.robotAt(0, 1) == 0);
	blocked.setPassable(0, 2, true);
	blocked.advanceFactories();
	blocked.advanceFactories();
	check(blocked.robotAt(0, 2) == 1 && blocked.robotCount() == 2);

	GameField corner(5, 5);
	corner.addFactory(RobotFactory(0, 0, 1, enemy));
	corner.advanceFactories();
	check(corner.robotAt(2, 0) == 0);

	GameField live(7, 7);
	Robot player(Robot::Team::Player);
	player.setVisionRadius(1);
	live.addRobot(player, 5, 0);
	live.addRobot(enemy, 6, 6);
	live.setPassable(5, 6, false);
	live.setPassable(6, 5, false);
	live.addFactory(RobotFactory(2, 2, 2, enemy));
	Game game(live, 0, 0);
	game.performAction(Game::Action::Right);
	check(game.turn() == 0 && game.field().robotCount() == 2);
	game.performAction(Game::Action::EndTurn);
	check(game.turn() == 1 && game.field().robotCount() == 2);
	game.performAction(Game::Action::EndTurn);
	check(game.turn() == 2 && game.field().robotCount() == 3);
	check(game.field().position(2) == std::make_pair(1, 2));
	check(!game.visibility().isKnownFactory(2, 2));

	GameField visible(7, 7);
	visible.addRobot(player, 2, 1);
	visible.addRobot(enemy, 6, 6);
	visible.addFactory(RobotFactory(2, 2, 5, enemy));
	Game observed(visible, 0);
	check(observed.visibility().isKnownFactory(2, 2));
	check(!observed.visibility().isKnownFactory(3, 3));
	observed.performAction(Game::Action::Left);
	check(!observed.visibility().isVisible(2, 2) && observed.visibility().isKnownFactory(2, 2));
	std::ostringstream output;
	ConsoleRenderer renderer(output);
	renderer.render(observed);
	check(output.str().find("P  .  F  ?  ?  ?  ?") != std::string::npos);

	GameField last(5, 5);
	last.addRobot(player, 0, 0);
	last.addRobot(enemy, 0, 1);
	last.addFactory(RobotFactory(2, 2, 1, enemy));
	Game ended(last, 0);
	ended.performAction(Game::Action::Right);
	check(ended.status() == Game::Status::Victory && ended.field().robotCount() == 2);
	Game level;
	check(level.field().width() == 10 && level.field().height() == 8);
	check(level.field().factoryCount() == 1 && level.field().factory(0).spawnInterval() == 5);

	GameField multiple(8, 8);
	multiple.addFactory(RobotFactory(1, 1, 1, enemy));
	multiple.addFactory(RobotFactory(5, 5, 2, enemy));
	multiple.advanceFactories();
	check(multiple.robotCount() == 1 && multiple.robotAt(0, 1) == 0);
	multiple.advanceFactories();
	check(multiple.robotCount() == 3 && multiple.robotAt(4, 5) != -1);

}

int TestSuite::run() {
	try {
		testRules();
		testRobot();
		testField();
		testGame();
		testInput();
		testVisibility();
		testComputer();
		testController();
		testFactories();
		Lab2Tests lab2;
		lab2.run();
		MovementAudit audit;
		audit.run();
		std::cout << "Passed " << checks_ << " checks.\n";
		return 0;
	} catch (const std::exception& error) {
		std::cerr << error.what() << '\n';
		return 1;
	}
}

void TestSuite::testRules() {
	for (int size : {GameRules::minimumFieldSize - 1, GameRules::maximumFieldSize + 1}) {
		std::string fieldError;
		std::string visibilityError;
		try {
			GameField field(size, GameRules::minimumFieldSize);
		} catch (const std::invalid_argument& error) {
			fieldError = error.what();
		}
		try {
			VisibilityMap visibility(size, GameRules::minimumFieldSize);
		} catch (const std::invalid_argument& error) {
			visibilityError = error.what();
		}
		check(!fieldError.empty() && fieldError == visibilityError);
		check(fieldError.find(std::to_string(size)) != std::string::npos);
	}
	for (int size : {GameRules::minimumFieldSize, GameRules::maximumFieldSize}) {
		GameField field(size, size);
		VisibilityMap visibility(size, size);
		Robot player(Robot::Team::Player);
		field.addRobot(player, size - 1, size - 1);
		visibility.update(field, 0);
		check(visibility.isVisible(size - 1, size - 1));
		check(!field.contains(size, size - 1));
	}
	Robot attacker(Robot::Team::Player);
	attacker.setAttack(INT_MAX);
	attacker.gainExperience(25);
	Robot target(Robot::Team::Enemy);
	target.setHealth(1);
	bool overflowRejected = false;
	try {
		attacker.interact(target);
	} catch (const std::overflow_error&) {
		overflowRejected = true;
	}
	check(overflowRejected);
	check(target.health() == 1 && attacker.experience() == 25 && attacker.rank() == 1);

	GameField empty(5, 5);
	empty.addRobot(Robot(Robot::Team::Player), 0, 0);
	check(Game(empty, 0, 0).status() == Game::Status::Victory);
	empty.addFactory(RobotFactory(1, 1, 2, target));
	Game waiting(empty, 0, 0);
	check(waiting.status() == Game::Status::Running);
	waiting.performAction(Game::Action::EndTurn);
	check(waiting.field().robotCount() == 1 && waiting.status() == Game::Status::Running);
	waiting.performAction(Game::Action::EndTurn);
	check(waiting.field().robotCount() == 2 && waiting.field().robotAt(0, 1) == 1);
	check(waiting.performAction(Game::Action::Right) == Game::Event::Killed);
	check(waiting.status() == Game::Status::Victory);

	std::istringstream input("1\na\nq\n");
	std::ostringstream output;
	GameController controller(input, output, Game(LevelFactory().create(), 0, 0));
	controller.run();
	check(output.str().find("Путь закрыт. Ход завершён.") != std::string::npos);
	check(output.str().find("Начался следующий ход. Запас перемещения: 4.") != std::string::npos);
}
