#ifndef SLOWSTATUS_H
#define SLOWSTATUS_H
#include "StatusEffect.h"
#include "Lab2Rules.h"
class SlowStatus : public StatusEffect {
public:
	explicit SlowStatus(int value = 1);
	Kind kind() const override;
	int value() const override;
	std::unique_ptr<StatusEffect> clone() const override;
	void merge(const StatusEffect& other) override;
	void endTurn(Robot& robot) override;
private:
	int value_;
};
#endif
