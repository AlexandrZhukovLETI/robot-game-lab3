#include "Inventory.h"
#include "Robot.h"
#include "AttackBoostStatus.h"
#include "Lab2Rules.h"
#include <limits>
#include <stdexcept>
std::size_t Inventory::index(Item item) const {
	const int value = static_cast<int>(item);
	if (value < 0 || value > 2) throw std::invalid_argument("Unknown item");
	return static_cast<std::size_t>(value);
}
int Inventory::count(Item item) const { return counts_.at(index(item)); }
void Inventory::add(Item item) {
	int& amount = counts_.at(index(item));
	if (amount == std::numeric_limits<int>::max()) throw std::overflow_error("Inventory is full");
	++amount;
}
bool Inventory::use(Item item, Robot& robot) {
	int& amount = counts_.at(index(item));
	if (amount == 0 || !robot.isAlive()) return false;
	switch (item) {
	case Item::Health: robot.heal(Lab2Rules::healthItem); break;
	case Item::Energy: robot.restoreEnergy(Lab2Rules::energyItem); break;
	case Item::Attack: robot.addStatus(AttackBoostStatus()); break;
	}
	--amount;
	return true;
}
