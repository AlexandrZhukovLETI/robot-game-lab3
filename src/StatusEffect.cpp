#include "StatusEffect.h"
#include "GameRules.h"
#include <stdexcept>

void StatusEffect::apply(Robot&) {}
void StatusEffect::endTurn(Robot&) {}
int StatusEffect::absorb(int damage) { return damage; }


int StatusEffect::mergedValue(const StatusEffect& other) const {
	if (other.kind() != kind()) {
		throw std::invalid_argument("Different status kinds");
	}
	return GameRules().checkedIncrease(value(), other.value());
}
