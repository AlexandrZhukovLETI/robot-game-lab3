#ifndef ABILITY_H
#define ABILITY_H
#include <cstddef>
#include <memory>
class GameField;
class Ability {
public:
	enum class Kind { Area, Ranged, Healing, Teleport };
	virtual ~Ability() = 0;
	virtual Kind kind() const = 0;
	virtual int level() const = 0;
	virtual int energyCost() const = 0;
	virtual bool canApply(const GameField& field, std::size_t actor, int row, int column) const = 0;
	virtual void apply(GameField& field, std::size_t actor, int row, int column) const = 0;
	virtual std::shared_ptr<const Ability> upgraded() const = 0;
};
#endif
