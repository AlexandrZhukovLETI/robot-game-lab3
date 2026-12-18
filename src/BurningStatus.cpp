#include "BurningStatus.h"
#include "Robot.h"
#include <limits>
#include <stdexcept>
BurningStatus::BurningStatus(int value) : value_(value) {
	if (value < 1) throw std::invalid_argument("Status value must be positive");
}
StatusEffect::Kind BurningStatus::kind() const { return Kind::Burning; }
int BurningStatus::value() const { return value_; }
std::unique_ptr<StatusEffect> BurningStatus::clone() const { return std::make_unique<BurningStatus>(*this); }
void BurningStatus::merge(const StatusEffect& other) {
	value_ = mergedValue(other);
}
void BurningStatus::endTurn(Robot& robot) { if (value_ > 0) { --value_; robot.takeDamage(Lab2Rules::burningDamage); } }
