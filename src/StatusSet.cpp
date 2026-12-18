#include "StatusSet.h"
#include "Robot.h"
#include <algorithm>
StatusSet::StatusSet(const StatusSet& other) {
	for (const auto& effect : other.effects_) effects_.push_back(effect->clone());
}
StatusSet& StatusSet::operator=(const StatusSet& other) {
	StatusSet copy(other);
	effects_.swap(copy.effects_);
	return *this;
}
void StatusSet::add(const StatusEffect& effect, Robot& robot) {
	auto copy = effect.clone();
	copy->apply(robot);
	if (copy->value() == 0) return;
	for (auto& existing : effects_) {
		if (existing->kind() == copy->kind()) { existing->merge(*copy); return; }
	}
	effects_.push_back(std::move(copy));
}
int StatusSet::value(StatusEffect::Kind kind) const {
	for (const auto& effect : effects_) if (effect->kind() == kind) return effect->value();
	return 0;
}
bool StatusSet::remove(StatusEffect::Kind kind) {
	for (auto it = effects_.begin(); it != effects_.end(); ++it) {
		if ((*it)->kind() == kind) { effects_.erase(it); return true; }
	}
	return false;
}
void StatusSet::clearExpired() {
	for (auto it = effects_.begin(); it != effects_.end();) {
		if ((*it)->value() == 0) it = effects_.erase(it); else ++it;
	}
}
void StatusSet::endTurn(Robot& robot) {
	for (auto& effect : effects_) effect->endTurn(robot);
	clearExpired();
}
int StatusSet::absorb(int damage) {
	for (auto& effect : effects_) damage = effect->absorb(damage);
	return damage;
}
