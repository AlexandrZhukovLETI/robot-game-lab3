#include "TeleportAbility.h"
#include "GameField.h"
#include "Lab2Rules.h"
#include <algorithm>
#include <limits>
#include <stdexcept>
TeleportAbility::TeleportAbility(int level) : level_(level) {
	GameRules().requireRange(level, 1, Lab2Rules::maximumAbilityLevel, "Ability level");
}
Ability::Kind TeleportAbility::kind() const { return Kind::Teleport; }
int TeleportAbility::level() const { return level_; }
int TeleportAbility::energyCost() const { return std::max(1, Lab2Rules::teleportCost - level_ + 1); }
bool TeleportAbility::canApply(const GameField& field, std::size_t actor, int row, int column) const {
	const auto origin = field.position(actor);
	return field.robot(actor).isAlive() && !field.robot(actor).isSlowed() && field.contains(row, column) &&
		field.cell(row, column).isPassable() && field.robotAt(row, column) == -1 &&
		field.distance(origin.first, origin.second, row, column) <= 5;
}
void TeleportAbility::apply(GameField& field, std::size_t actor, int row, int column) const {
	if (!canApply(field, actor, row, column)) throw std::invalid_argument("Invalid ability target");
	field.teleportRobot(actor, row, column);
}
std::shared_ptr<const Ability> TeleportAbility::upgraded() const {
	return std::make_shared<TeleportAbility>(GameRules().checkedIncrease(level_, 1));
}
