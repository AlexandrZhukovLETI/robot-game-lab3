#include "StatusGenerator.h"
#include "SlowStatus.h"
#include "OverloadStatus.h"
#include "BurningStatus.h"
#include "ShieldStatus.h"
#include "PickupStatus.h"
StatusGenerator::StatusGenerator(unsigned int seed) : generator_(seed) {}
std::unique_ptr<StatusEffect> StatusGenerator::create() {
	std::uniform_int_distribution<int> kind(0, 4);
	switch (kind(generator_)) {
	case 0: return std::make_unique<SlowStatus>();
	case 1: return std::make_unique<OverloadStatus>();
	case 2: return std::make_unique<BurningStatus>();
	case 3: return std::make_unique<ShieldStatus>();
	default: return std::make_unique<PickupStatus>(static_cast<Inventory::Item>(generator_() % 3));
	}
}
void StatusGenerator::populate(GameField& field) {
	std::discrete_distribution<int> count({70, 25, 5});
	for (int row = 0; row < field.height(); ++row) {
		for (int column = 0; column < field.width(); ++column) {
			if (!field.cell(row, column).isPassable()) continue;
			const int amount = count(generator_);
			for (int index = 0; index < amount && field.cell(row, column).statusCount() < 2; ++index)
				field.addCellStatus(row, column, *create());
		}
	}
}
