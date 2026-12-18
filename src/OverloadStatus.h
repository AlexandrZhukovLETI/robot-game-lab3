#ifndef OVERLOADSTATUS_H
#define OVERLOADSTATUS_H
#include "StatusEffect.h"
#include "Lab2Rules.h"
class OverloadStatus : public StatusEffect {
public:
	explicit OverloadStatus(int value = 1);
	Kind kind() const override;
	int value() const override;
	std::unique_ptr<StatusEffect> clone() const override;
	void merge(const StatusEffect& other) override;

private:
	int value_;
};
#endif
