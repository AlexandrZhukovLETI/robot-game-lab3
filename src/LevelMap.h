#pragma once
#include "GameField.h"
#include <string>
class LevelMap {
public:
	GameField build(const std::string& layout, int strength, unsigned seed) const;
};
