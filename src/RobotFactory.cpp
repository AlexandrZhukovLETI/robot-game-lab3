#include "RobotFactory.h"

#include <limits>
#include <stdexcept>

RobotFactory::RobotFactory(int row, int column, int spawnInterval, const Robot& prototype)
	: row_(row), column_(column), spawnInterval_(spawnInterval), prototype_(prototype) {
	GameRules rules;
	rules.requireRange(row, 0, GameRules::maximumFieldSize - 2, "Factory row");
	rules.requireRange(column, 0, GameRules::maximumFieldSize - 2, "Factory column");
	rules.requireRange(spawnInterval, 1, std::numeric_limits<int>::max(), "Factory interval");
	if (prototype.team() != Robot::Team::Enemy || !prototype.isAlive()) {
		throw std::invalid_argument("Factory requires a living enemy prototype");
	}
}

int RobotFactory::row() const { return row_; }
int RobotFactory::column() const { return column_; }
int RobotFactory::spawnInterval() const { return spawnInterval_; }

bool RobotFactory::occupies(int row, int column) const {
	return row >= row_ && row <= row_ + 1 && column >= column_ && column <= column_ + 1;
}

bool RobotFactory::advanceTurn() {
	++elapsedTurns_;
	if (elapsedTurns_ == spawnInterval_) {
		elapsedTurns_ = 0;
		return true;
	}
	return false;
}

Robot RobotFactory::createRobot() const { return prototype_; }

std::array<std::pair<int, int>, 8> RobotFactory::adjacentCells() const {
	return {{{row_ - 1, column_}, {row_ - 1, column_ + 1},
		{row_ + 2, column_}, {row_ + 2, column_ + 1},
		{row_, column_ - 1}, {row_ + 1, column_ - 1},
		{row_, column_ + 2}, {row_ + 1, column_ + 2}}};
}
