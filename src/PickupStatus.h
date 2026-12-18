#ifndef PICKUP_STATUS_H
#define PICKUP_STATUS_H
#include "StatusEffect.h"
#include "Inventory.h"
class PickupStatus : public StatusEffect {
public:
	explicit PickupStatus(Inventory::Item item);
	Kind kind() const override;
	int value() const override;
	std::unique_ptr<StatusEffect> clone() const override;
	void merge(const StatusEffect& other) override;
	void apply(Robot& robot) override;
private:
	Inventory::Item item_;
};
#endif
