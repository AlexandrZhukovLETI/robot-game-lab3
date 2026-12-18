#include "ShieldStatus.h"
#include "Robot.h"
#include <limits>
#include <stdexcept>
ShieldStatus::ShieldStatus(int value) : value_(value) {
	if (value < 1) throw std::invalid_argument("Status value must be positive");
}
StatusEffect::Kind ShieldStatus::kind() const { return Kind::Shield; }
int ShieldStatus::value() const { return value_; }
std::unique_ptr<StatusEffect> ShieldStatus::clone() const { return std::make_unique<ShieldStatus>(*this); }
void ShieldStatus::merge(const StatusEffect& other) {
	value_ = mergedValue(other);
}
int ShieldStatus::absorb(int damage) { if (damage <= value_) return 0; const int remaining = damage - value_; value_ = 0; return remaining; }
