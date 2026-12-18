#include "OverloadStatus.h"
#include "Robot.h"
#include <limits>
#include <stdexcept>
OverloadStatus::OverloadStatus(int value) : value_(value) {
	if (value < 1) throw std::invalid_argument("Status value must be positive");
}
StatusEffect::Kind OverloadStatus::kind() const { return Kind::Overload; }
int OverloadStatus::value() const { return value_; }
std::unique_ptr<StatusEffect> OverloadStatus::clone() const { return std::make_unique<OverloadStatus>(*this); }
void OverloadStatus::merge(const StatusEffect& other) {
	if (other.kind() != kind()) throw std::invalid_argument("Different status kinds");
	value_ = 1;
}
