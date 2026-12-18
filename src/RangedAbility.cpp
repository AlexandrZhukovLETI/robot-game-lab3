#include "RangedAbility.h"
#include "GameField.h"
#include "Lab2Rules.h"
#include "BurningStatus.h"
#include <algorithm>
#include <limits>
#include <stdexcept>
RangedAbility::RangedAbility(int level) : level_(level) {
	GameRules().requireRange(level, 1, Lab2Rules::maximumAbilityLevel, "Ability level");
}
Ability::Kind RangedAbility::kind() const { return Kind::Ranged; }
int RangedAbility::level() const { return level_; }
int RangedAbility::energyCost() const { return Lab2Rules::rangedCost; }
bool RangedAbility::canApply(const GameField& field, std::size_t actor, int row, int column) const {
	if (!field.contains(row, column)) return false;
	const int target = field.robotAt(row, column);
	const auto origin = field.position(actor);
	return target >= 0 && static_cast<std::size_t>(target) != actor && field.robot(actor).isAlive() &&
		field.distance(origin.first, origin.second, row, column) <= 3;
}
void RangedAbility::apply(GameField& field, std::size_t actor, int row, int column) const {
	if (!canApply(field, actor, row, column)) throw std::invalid_argument("Invalid ability target");
	const auto target = static_cast<std::size_t>(field.robotAt(row, column));
	field.damageRobot(actor, target, static_cast<int>(std::min<long long>(std::numeric_limits<int>::max(), Lab2Rules::rangedDamage + (static_cast<long long>(level_) - 1) * Lab2Rules::damageUpgrade)));
	field.addRobotStatus(target, BurningStatus());
}
std::shared_ptr<const Ability> RangedAbility::upgraded() const {
	return std::make_shared<RangedAbility>(GameRules().checkedIncrease(level_, 1));
}
