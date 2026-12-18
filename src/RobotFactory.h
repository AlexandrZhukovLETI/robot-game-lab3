#ifndef ROBOT_FACTORY_H
#define ROBOT_FACTORY_H

#include "Robot.h"

#include <array>
#include <utility>

class RobotFactory {
public:
	RobotFactory(int row, int column, int spawnInterval, const Robot& prototype);
	int row() const;
	int column() const;
	int spawnInterval() const;
	bool occupies(int row, int column) const;
	bool advanceTurn();
	Robot createRobot() const;
	std::array<std::pair<int, int>, 8> adjacentCells() const;

private:
	int row_;
	int column_;
	int spawnInterval_;
	int elapsedTurns_ = 0;
	Robot prototype_;
};

#endif
