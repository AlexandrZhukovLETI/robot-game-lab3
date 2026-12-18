#ifndef GRID_GEOMETRY_H
#define GRID_GEOMETRY_H

#include <cstddef>

class GridGeometry {
public:
	GridGeometry(int width, int height);
	int width() const;
	int height() const;
	std::size_t cellCount() const;
	bool contains(int row, int column) const;
	std::size_t index(int row, int column) const;

private:
	int width_;
	int height_;
};

#endif
