#pragma once
#include "LevelMap.h"
class FixedLevels {
public:
	explicit FixedLevels(std::string maps) {
		std::size_t start = 0;
		for (;;) {
			auto end = maps.find('|',start);
			layouts_.push_back(maps.substr(start,end-start));
			if (end == std::string::npos) break;
			start = end+1;
		}
		for (const auto& layout : layouts_) LevelMap().build(layout,0,0);
	}
	bool last(int level) const { return static_cast<std::size_t>(level) == layouts_.size(); }
	GameField create(int level, unsigned) const {
		return LevelMap().build(layouts_.at(level - 1), 0, static_cast<unsigned>(level));
	}
private:
	std::vector<std::string> layouts_;
};
