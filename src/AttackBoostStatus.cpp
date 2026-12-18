#include "AttackBoostStatus.h"
#include "Robot.h"
#include <limits>
#include <stdexcept>
AttackBoostStatus::AttackBoostStatus(int value) : value_(value) {
	if (value < 1) throw std::invalid_argument("Status value must be positive");
}
StatusEffect::Kind AttackBoostStatus::kind() const { return Kind::AttackBoost; }
int AttackBoostStatus::value() const { return value_; }
std::unique_ptr<StatusEffect> AttackBoostStatus::clone() const { return std::make_unique<AttackBoostStatus>(*this); }
void AttackBoostStatus::merge(const StatusEffect& other) {
	value_ = mergedValue(other);
}
void AttackBoostStatus::endTurn(Robot&) { if (value_ > 0) --value_; }
