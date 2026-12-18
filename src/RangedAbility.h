#ifndef RANGEDABILITY_H
#define RANGEDABILITY_H
#include "Ability.h"
class RangedAbility : public Ability {
public:
	explicit RangedAbility(int level = 1);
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
