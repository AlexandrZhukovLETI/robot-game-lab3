#ifndef CELL_H
#define CELL_H

#include "GameRules.h"
#include "StatusEffect.h"
#include <vector>
#include <random>

class Cell {
public:
	explicit Cell(bool passable = true, int movementCost = GameRules::minimumMovementCost);
	bool isPassable() const;
	int movementCost() const;
	void setPassable(bool value);
	void setMovementCost(int value);
	void addStatus(const StatusEffect& status);
	std::size_t statusCount() const;
	void enter(Robot& robot, std::mt19937& generator);

private:
	std::vector<std::shared_ptr<const StatusEffect>> statuses_;
	bool passable_;
	int movementCost_;
};

#endif
