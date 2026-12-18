#include "MovementAudit.h"

#include <chrono>
#include <climits>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

void MovementAudit::check(bool condition) {
	++checks_;
	if (!condition) {
		throw std::runtime_error("Movement audit failed at check " + std::to_string(checks_));
	}
}

void MovementAudit::testCosts() {
	for (int cost = 1; cost <= 9; ++cost) {
		for (int budget = 0; budget <= 30; ++budget) {
			GameField field(5, 5);
			Robot robot(Robot::Team::Player);
			robot.setSpeed(30);
			field.addRobot(robot, 2, 2);
			field.setMovementCost(2, 3, cost);
			int remaining = budget;
			const bool moved = field.moveRobot(0, 2, 3, remaining);
			check(moved == (budget >= cost));
			check(remaining == (moved ? budget - cost : budget));
			check(field.position(0) == (moved ? std::make_pair(2, 3) : std::make_pair(2, 2)));
			check(field.robot(0).energy() == robot.energy());
		}
	}
	GameField field(5, 5);
	field.addRobot(Robot(Robot::Team::Player), 2, 2);
	field.setMovementCost(2, 2, 9);
	int budget = 4;
	check(field.moveRobot(0, 2, 3, budget) && budget == 3);
	check(!field.moveRobot(0, 2, 2, budget) && budget == 3);
}

void MovementAudit::testObstacles() {
	GameField field(7, 7);
	field.addRobot(Robot(Robot::Team::Player), 2, 2);
	field.addRobot(Robot(Robot::Team::Enemy), 2, 3);
	field.setPassable(1, 2, false);
	field.addFactory(RobotFactory(3, 2, 5, Robot(Robot::Team::Enemy)));
	const std::vector<std::pair<int, int>> forbidden{{1, 2}, {2, 3}, {3, 2}, {1, 1},
		{2, 2}, {2, 4}, {-1, 2}, {7, 2}, {INT_MIN, 2}, {INT_MAX, 2}};
	for (const auto& destination : forbidden) {
		int budget = 4;
		check(!field.moveRobot(0, destination.first, destination.second, budget));
		check(budget == 4 && field.position(0) == std::make_pair(2, 2));
	}
	for (int invalid : {-1, 5}) {
		bool rejected = false;
		try {
			field.moveRobot(0, 2, 1, invalid);
		} catch (const std::invalid_argument&) {
			rejected = true;
		}
		check(rejected);
	}
	GameField battle(7, 7);
	Robot player(Robot::Team::Player);
	player.setEnergy(0);
	battle.addRobot(player, 2, 2);
	battle.setMovementCost(2, 3, 9);
	battle.addRobot(Robot(Robot::Team::Enemy), 2, 3);
	Game game(battle, 0, 10);
	check(game.performAction(Game::Action::Right) == Game::Event::Attacked);
	check(game.field().position(0) == std::make_pair(2, 2));
	check(game.turn() == 1 && game.field().robot(0).energy() == 2);
}

void MovementAudit::checkState(const Game& game) {
	const GameField& field = game.field();
	std::vector<bool> occupied(static_cast<std::size_t>(field.width() * field.height()), false);
	check(field.robotCount() <= occupied.size());
	check(game.remainingMovement() >= 0 && game.remainingMovement() <= field.robot(0).speed());
	for (std::size_t index = 0; index < field.robotCount(); ++index) {
		const Robot& robot = field.robot(index);
		check(robot.health() >= 0 && robot.health() <= robot.maximumHealth());
		check(robot.energy() >= 0 && robot.energy() <= robot.maximumEnergy());
		if (!robot.isAlive()) {
			continue;
		}
		const auto [row, column] = field.position(index);
		check(field.contains(row, column));
		check(field.cell(row, column).isPassable() && field.factoryAt(row, column) == -1);
		const auto cell = static_cast<std::size_t>(row * field.width() + column);
		check(!occupied[cell]);
		occupied[cell] = true;
	}
}

void MovementAudit::testLongGames() {
	std::mt19937 commands(23);
	int actions = 0;
	const auto started = std::chrono::steady_clock::now();
	for (unsigned int seed = 0; seed < 20; ++seed) {
		GameField field(10, 8);
		Robot player(Robot::Team::Player);
		player.setMaximumHealth(1000000);
		player.setHealth(1000000);
		field.addRobot(player, 7, 0);
		Robot enemy(Robot::Team::Enemy);
		enemy.setMaximumHealth(40);
		enemy.setSpeed(2);
		field.addRobot(enemy, 0, 9);
		field.addFactory(RobotFactory(2, 6, 1, enemy));
		for (int row = 0; row < 8; ++row) {
			for (int column = 0; column < 10; ++column) {
				if (field.cell(row, column).isPassable()) {
					field.setMovementCost(row, column, 1 + (row + column) % 9);
				}
			}
		}
		Game game(field, 0, seed);
		for (int action = 0; action < 1000 && game.status() == Game::Status::Running; ++action) {
			game.performAction(static_cast<Game::Action>(commands() % 5));
			checkState(game);
			++actions;
		}
	}
	const auto elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - started).count();
	std::cout << "Stress: " << actions << " actions, 20 seeds, " << elapsed << " seconds (including invariant checks).\n";
	GameField dense(30, 30);
	Robot player(Robot::Team::Player);
	player.setMaximumHealth(1000000);
	player.setHealth(1000000);
	dense.addRobot(player, 0, 0);
	Robot enemy(Robot::Team::Enemy);
	enemy.setAttack(0);
	enemy.setSpeed(30);
	for (int row = 0; row < 30; ++row) {
		for (int column = 0; column < 30; ++column) {
			if (row != 0 || column != 0) {
				dense.addRobot(enemy, row, column);
			}
		}
	}
	Game maximum(dense, 0, 1);
	const auto denseStarted = std::chrono::steady_clock::now();
	for (int turn = 0; turn < 100; ++turn) {
		maximum.performAction(Game::Action::EndTurn);
	}
	const auto denseElapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - denseStarted).count();
	checkState(maximum);
	check(maximum.turn() == 100);
	std::cout << "Dense board: 900 robots, 100 turns, " << denseElapsed << " seconds.\n";
}

void MovementAudit::run() {
	testCosts();
	testObstacles();
	testLongGames();
	std::cout << "Movement audit passed: " << checks_ << " assertions.\n";
}
