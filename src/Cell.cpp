#include "Cell.h"
#include "Robot.h"
#include <stdexcept>

Cell::Cell(bool passable, int movementCost) : passable_(passable), movementCost_(movementCost) {
	GameRules().requireRange(movementCost, GameRules::minimumMovementCost, GameRules::maximumMovementCost, "Movement cost");
}

bool Cell::isPassable() const { return passable_; }
int Cell::movementCost() const { return movementCost_; }

void Cell::setPassable(bool value) { passable_ = value; }
void Cell::setMovementCost(int value) {
	GameRules().requireRange(value, GameRules::minimumMovementCost, GameRules::maximumMovementCost, "Movement cost");
	movementCost_ = value;
}
void Cell::addStatus(const StatusEffect& status) {
	if (!passable_ || statuses_.size() >= 2) throw std::logic_error("Cell cannot accept another status");
	statuses_.push_back(status.clone());
}
std::size_t Cell::statusCount() const { return statuses_.size(); }
void Cell::enter(Robot& robot, std::mt19937& generator) {
	for (const auto& status : statuses_) robot.addStatus(*status);
	if (!statuses_.empty()) {
		std::uniform_int_distribution<std::size_t> choose(0, statuses_.size() - 1);
		statuses_.erase(statuses_.begin() + static_cast<std::ptrdiff_t>(choose(generator)));
	}
}
