#ifndef AREAABILITY_H
#define AREAABILITY_H
#include "Ability.h"
class AreaAbility : public Ability {
public:
	explicit AreaAbility(int level = 1);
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
