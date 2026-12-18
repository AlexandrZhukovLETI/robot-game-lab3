#ifndef SHIELDSTATUS_H
#define SHIELDSTATUS_H
#include "StatusEffect.h"
#include "Lab2Rules.h"
class ShieldStatus : public StatusEffect {
public:
	explicit ShieldStatus(int value = Lab2Rules::shieldPower);
	Kind kind() const override;
	int value() const override;
	std::unique_ptr<StatusEffect> clone() const override;
	void merge(const StatusEffect& other) override;
	int absorb(int damage) override;
private:
	int value_;
};
#endif
