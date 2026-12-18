#ifndef HEALINGABILITY_H
#define HEALINGABILITY_H
#include "Ability.h"
class HealingAbility : public Ability {
public:
	explicit HealingAbility(int level = 1);
	Kind kind() const override;
	int level() const override;
	int energyCost() const override;
	bool canApply(const GameField& field, std::size_t actor, int row, int column) const override;
	void apply(GameField& field, std::size_t actor, int row, int column) const override;
	std::shared_ptr<const Ability> upgraded() const override;
private:
	int level_;
};
#endif
