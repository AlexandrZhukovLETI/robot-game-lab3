#include "HealingAbility.h"
#include "GameField.h"
#include "Lab2Rules.h"
#include "ShieldStatus.h"
#include <algorithm>
#include <limits>
#include <stdexcept>
HealingAbility::HealingAbility(int level) : level_(level) {
	GameRules().requireRange(level, 1, Lab2Rules::maximumAbilityLevel, "Ability level");
}
Ability::Kind HealingAbility::kind() const { return Kind::Healing; }
int HealingAbility::level() const { return level_; }
int HealingAbility::energyCost() const { return Lab2Rules::healingCost; }
bool HealingAbility::canApply(const GameField& field, std::size_t actor, int, int) const {
	return field.robot(actor).isAlive();
}
void HealingAbility::apply(GameField& field, std::size_t actor, int row, int column) const {
	if (!canApply(field, actor, row, column)) throw std::invalid_argument("Invalid ability target");
	const int amount = static_cast<int>(std::min<long long>(std::numeric_limits<int>::max(), Lab2Rules::healingPower + (static_cast<long long>(level_) - 1) * Lab2Rules::healingUpgrade));
	const int missing = field.robot(actor).maximumHealth() - field.robot(actor).health();
	field.healRobot(actor, amount);
	if (amount > missing) field.addRobotStatus(actor, ShieldStatus(amount - missing));
}
std::shared_ptr<const Ability> HealingAbility::upgraded() const {
	return std::make_shared<HealingAbility>(GameRules().checkedIncrease(level_, 1));
}
