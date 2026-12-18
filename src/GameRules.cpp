#include "GameRules.h"
#include <stdexcept>
#include <limits>

void GameRules::requireRange(int value, int minimum, int maximum, const std::string& name) const {
	if (value < minimum || value > maximum) {
		throw std::invalid_argument(name + " must be between " + std::to_string(minimum) +
			" and " + std::to_string(maximum) + "; received " + std::to_string(value));
	}
}


int GameRules::checkedIncrease(int value, int amount) const {
	requireRange(value, 0, std::numeric_limits<int>::max(), "Value");
	requireRange(amount, 0, std::numeric_limits<int>::max(), "Increase");
	if (amount > std::numeric_limits<int>::max() - value) {
		throw std::overflow_error("Integer increase exceeds the allowed range");
	}
	return value + amount;
}
