#include "VisibilityMap.h"

#include <cstdlib>
#include <stdexcept>

VisibilityMap::VisibilityMap(int width, int height) : geometry_(width, height) {
	visible_.resize(geometry_.cellCount(), false);
	knownMovementCosts_.resize(visible_.size(), 0);
	knownWalls_.resize(visible_.size(), false);
	knownFactories_.resize(visible_.size(), false);
}

bool VisibilityMap::isVisible(int row, int column) const { return visible_.at(geometry_.index(row, column)); }
bool VisibilityMap::isKnownWall(int row, int column) const { return knownWalls_.at(geometry_.index(row, column)); }

bool VisibilityMap::isKnownFactory(int row, int column) const { return knownFactories_.at(geometry_.index(row, column)); }

void VisibilityMap::update(const GameField& field, std::size_t observer) {
	if (field.width() != geometry_.width() || field.height() != geometry_.height()) {
		throw std::invalid_argument("Visibility map and field sizes differ");
	}
	const auto origin = field.position(observer);
	const int radius = field.robot(observer).visionRadius();
	for (int row = 0; row < geometry_.height(); ++row) {
		for (int column = 0; column < geometry_.width(); ++column) {
			const auto cellIndex = geometry_.index(row, column);
			visible_[cellIndex] = std::abs(row - origin.first) + std::abs(column - origin.second) <= radius;
			if (visible_[cellIndex]) {
				knownMovementCosts_[cellIndex] = field.cell(row, column).movementCost();
				knownWalls_[cellIndex] = !field.cell(row, column).isPassable();
				knownFactories_[cellIndex] = field.factoryAt(row, column) != -1;
			}
		}
	}
}

int VisibilityMap::knownMovementCost(int row, int column) const { return knownMovementCosts_.at(geometry_.index(row, column)); }
