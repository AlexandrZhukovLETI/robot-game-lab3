#include "SlowStatus.h"
#include "Robot.h"
#include <limits>
#include <stdexcept>
SlowStatus::SlowStatus(int value) : value_(value) {
	if (value < 1) throw std::invalid_argument("Status value must be positive");
}
StatusEffect::Kind SlowStatus::kind() const { return Kind::Slow; }
int SlowStatus::value() const { return value_; }
std::unique_ptr<StatusEffect> SlowStatus::clone() const { return std::make_unique<SlowStatus>(*this); }
void SlowStatus::merge(const StatusEffect& other) {
	value_ = mergedValue(other);
}
void SlowStatus::endTurn(Robot&) { if (value_ > 0) --value_; }
