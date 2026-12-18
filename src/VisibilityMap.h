#ifndef VISIBILITY_MAP_H
#define VISIBILITY_MAP_H

#include "GameField.h"
#include "GridGeometry.h"
#include <cstddef>
#include <vector>

class VisibilityMap {
public:
	VisibilityMap(int width, int height);
	void update(const GameField& field, std::size_t observer);
	bool isVisible(int row, int column) const;
	bool isKnownWall(int row, int column) const;
	bool isKnownFactory(int row, int column) const;
	int knownMovementCost(int row, int column) const;

private:
	GridGeometry geometry_;
	std::vector<bool> visible_;
	std::vector<bool> knownWalls_;
	std::vector<bool> knownFactories_;
	std::vector<int> knownMovementCosts_;
};

#endif
