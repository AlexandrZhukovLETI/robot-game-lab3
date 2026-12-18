#pragma once
#include "LevelMap.h"
#include <algorithm>
#include <numeric>
template<int Count>
class RandomLevels {
public:
	explicit RandomLevels(const std::string&) {}
	bool last(int level) const { return Count > 0 && level == Count; }
	GameField create(int level, unsigned seed) const {
		const int side = std::min(30, 8 + level);
		std::vector<std::string> rows(side,std::string(side,'.'));
		std::vector<int> cells(side*side);
		std::iota(cells.begin(),cells.end(),0);
		std::mt19937 generator(seed);
		std::shuffle(cells.begin(),cells.end(),generator);
		int used = 0;
		auto place = [&](char tile) {
			int pos = cells.at(used++);
			rows[pos/side][pos%side] = tile;
		};
		place('P');
		for (int i = 0; i < std::min(8,level+1); ++i) place('E');
		const int statuses = std::min(side*side-used-4,2*std::min(level,900));
		for (int i = 0; i < statuses; ++i) place('*');
		for (int i = 0; i < 4; ++i) place('2');
		std::string layout;
		for (const auto& row : rows) layout += row+" ";
		return LevelMap().build(layout,level - 1, seed);
	}
};
