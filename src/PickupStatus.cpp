#include "PickupStatus.h"
#include "Robot.h"
#include <stdexcept>
PickupStatus::PickupStatus(Inventory::Item item) : item_(item) { Inventory().count(item); }
StatusEffect::Kind PickupStatus::kind() const { return Kind::Pickup; }
int PickupStatus::value() const { return 0; }
std::unique_ptr<StatusEffect> PickupStatus::clone() const { return std::make_unique<PickupStatus>(*this); }
void PickupStatus::merge(const StatusEffect&) { throw std::logic_error("Pickup is immediate"); }
void PickupStatus::apply(Robot& robot) { if (robot.hasInventory()) robot.receiveItem(item_); }
