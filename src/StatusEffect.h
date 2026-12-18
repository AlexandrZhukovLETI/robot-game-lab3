#ifndef STATUS_EFFECT_H
#define STATUS_EFFECT_H

#include <memory>
class Robot;

class StatusEffect {
public:
	enum class Kind { Slow, Overload, Burning, Shield, Pickup, AttackBoost };
	virtual ~StatusEffect() = default;
	virtual Kind kind() const = 0;
	virtual int value() const = 0;
	virtual std::unique_ptr<StatusEffect> clone() const = 0;
	virtual void merge(const StatusEffect& other) = 0;
	virtual void apply(Robot& robot);
	virtual void endTurn(Robot& robot);
	virtual int absorb(int damage);
protected:
	int mergedValue(const StatusEffect& other) const;
};

#endif
