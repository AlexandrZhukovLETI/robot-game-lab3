#include "LevelFactory.h"
#include "StatusGenerator.h"
#include <random>

#include <array>
#include <utility>

GameField LevelFactory::create() const {
	GameField field(GameRules::levelWidth, GameRules::levelHeight);
	const std::array<std::pair<int, int>, 6> walls{{{6, 1}, {6, 4}, {5, 2}, {4, 3}, {3, 1}, {3, 4}}};
	for (const auto& wall : walls) {
		field.setPassable(wall.first, wall.second, false);
	}
	field.setMovementCost(7, 1, 2);
	field.setMovementCost(7, 2, 3);
	field.setMovementCost(2, 2, 2);
	field.setMovementCost(0, 3, 3);
	Robot player(Robot::Team::Player);
	player.setEnergy(GameRules::levelPlayerStartingEnergy);
	player.setVisionRadius(GameRules::levelPlayerVision);
	field.addRobot(player, 7, 0);
	Robot enemy(Robot::Team::Enemy);
	enemy.setMaximumHealth(GameRules::levelEnemyHealth);
	enemy.setSpeed(GameRules::levelEnemySpeed);
	enemy.setEnergy(GameRules::levelStartingEnergy);
	field.addRobot(enemy, 0, 9);
	field.addRobot(enemy, 7, 9);
	field.addRobot(enemy, 0, 0);
	field.addFactory(RobotFactory(2, 6, GameRules::levelSpawnInterval, enemy));
	StatusGenerator(std::random_device{}()).populate(field);
	return field;
}
