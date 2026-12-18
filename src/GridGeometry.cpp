#include "GridGeometry.h"
#include "GameRules.h"

#include <stdexcept>

GridGeometry::GridGeometry(int width, int height) : width_(width), height_(height) {
	GameRules rules;
	rules.requireRange(width, GameRules::minimumFieldSize, GameRules::maximumFieldSize, "Field width");
	rules.requireRange(height, GameRules::minimumFieldSize, GameRules::maximumFieldSize, "Field height");
}

int GridGeometry::width() const { return width_; }
int GridGeometry::height() const { return height_; }
std::size_t GridGeometry::cellCount() const {
	return static_cast<std::size_t>(width_) * static_cast<std::size_t>(height_);
}

bool GridGeometry::contains(int row, int column) const {
	return row >= 0 && row < height_ && column >= 0 && column < width_;
}

std::size_t GridGeometry::index(int row, int column) const {
	if (!contains(row, column)) {
		throw std::out_of_range("Cell is outside the field");
	}
	return static_cast<std::size_t>(row) * static_cast<std::size_t>(width_) +
		static_cast<std::size_t>(column);
}
