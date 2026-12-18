#ifndef ATTACKBOOSTSTATUS_H
#define ATTACKBOOSTSTATUS_H
#include "StatusEffect.h"
#include "Lab2Rules.h"
class AttackBoostStatus : public StatusEffect {
public:
	explicit AttackBoostStatus(int value = Lab2Rules::attackTurns);
	Kind kind() const override;
	int value() const override;
	std::unique_ptr<StatusEffect> clone() const override;
	void merge(const StatusEffect& other) override;
	void endTurn(Robot& robot) override;
private:
	int value_;
};
#endif
