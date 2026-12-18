#ifndef BURNINGSTATUS_H
#define BURNINGSTATUS_H
#include "StatusEffect.h"
#include "Lab2Rules.h"
class BurningStatus : public StatusEffect {
public:
	explicit BurningStatus(int value = Lab2Rules::burningTurns);
	Kind kind() const override;
	int value() const override;
	std::unique_ptr<StatusEffect> clone() const override;
	void merge(const StatusEffect& other) override;
	void endTurn(Robot& robot) override;
private:
	int value_;
};
#endif
