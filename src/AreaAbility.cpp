#include "AreaAbility.h"
#include "GameField.h"
#include "Lab2Rules.h"
#include "OverloadStatus.h"
#include <algorithm>
#include <limits>
#include <stdexcept>
AreaAbility::AreaAbility(int level) : level_(level) {
	GameRules().requireRange(level, 1, Lab2Rules::maximumAbilityLevel, "Ability level");
}
Ability::Kind AreaAbility::kind() const { return Kind::Area; }
int AreaAbility::level() const { return level_; }
int AreaAbility::energyCost() const { return Lab2Rules::areaCost; }
bool AreaAbility::canApply(const GameField& field, std::size_t actor, int, int) const {
	return field.robot(actor).isAlive();
}
void AreaAbility::apply(GameField& field, std::size_t actor, int row, int column) const {
	if (!canApply(field, actor, row, column)) throw std::invalid_argument("Invalid ability target");
	const auto origin = field.position(actor);
	const int damage = field.robot(actor).attack();
	for (std::size_t target = 0; target < field.robotCount(); ++target) {
		if (target == actor || !field.robot(target).isAlive()) continue;
		const auto position = field.position(target);
		if (field.distance(origin.first, origin.second, position.first, position.second) <= level_) {
			field.damageRobot(actor, target, damage);
			field.addRobotStatus(target, OverloadStatus());
		}
	}
}
std::shared_ptr<const Ability> AreaAbility::upgraded() const {
	return std::make_shared<AreaAbility>(GameRules().checkedIncrease(level_, 1));
}
