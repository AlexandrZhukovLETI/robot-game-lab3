#ifndef GAME_FIELD_H
#define GAME_FIELD_H

#include "Cell.h"
#include "GridGeometry.h"
#include "Robot.h"
#include "RobotFactory.h"

#include <cstddef>
#include <utility>
#include <vector>

class GameField {
public:
	GameField(int width, int height);
	enum class AbilityResult { Applied, Unknown, InvalidTarget, NoEnergy, Overloaded, Inactive };
	int width() const;
	int height() const;
	bool contains(int row, int column) const;
	const Cell& cell(int row, int column) const;
	void setPassable(int row, int column, bool passable);
	void setMovementCost(int row, int column, int cost);
	std::size_t addRobot(const Robot& robot, int row, int column);
	std::size_t robotCount() const;
	Robot::Interaction interactRobots(std::size_t actor, std::size_t target);
	void restoreRobotEnergy(std::size_t index, int amount);
	const Robot& robot(std::size_t index) const;
	std::pair<int, int> position(std::size_t index) const;
	int robotAt(int row, int column) const;
	void addFactory(const RobotFactory& factory);
	std::size_t factoryCount() const;
	const RobotFactory& factory(std::size_t index) const;
	int factoryAt(int row, int column) const;
	void advanceFactories();
	bool moveRobot(std::size_t index, int row, int column, int& remainingMovement);

	void seed(unsigned int seed);
	int distance(int fromRow, int fromColumn, int toRow, int toColumn) const;
	void addCellStatus(int row, int column, const StatusEffect& status);
	void addRobotStatus(std::size_t index, const StatusEffect& status);
	void damageRobot(std::size_t actor, std::size_t target, int amount);
	void healRobot(std::size_t index, int amount);
	bool teleportRobot(std::size_t index, int row, int column);
	void endRobotTurn(std::size_t index);
	void transferPlayer(std::size_t index, Robot player);
	void selectPlayer(std::size_t index);
	void learnAbility(std::size_t index, Ability::Kind kind);
	void chooseAbility(std::size_t index, Ability::Kind kind);
	void initializeEnemyAbilities();
	AbilityResult useAbility(std::size_t actor, Ability::Kind kind, int row, int column);
	bool useItem(std::size_t index, Inventory::Item item);
private:
	std::optional<std::size_t> playerIndex_;
	std::mt19937 generator_{0};
	GridGeometry geometry_;
	std::vector<Cell> cells_;
	std::vector<Robot> robots_;
	std::vector<RobotFactory> factories_;
	std::vector<std::pair<int, int>> positions_;
};

#endif
