#ifndef STATUS_SET_H
#define STATUS_SET_H
#include "StatusEffect.h"
#include <vector>
class StatusSet {
public:
	StatusSet() = default;
	StatusSet(const StatusSet& other);
	StatusSet& operator=(const StatusSet& other);
	void add(const StatusEffect& effect, Robot& robot);
	int value(StatusEffect::Kind kind) const;
	bool remove(StatusEffect::Kind kind);
	void endTurn(Robot& robot);
	int absorb(int damage);
private:
	std::vector<std::unique_ptr<StatusEffect>> effects_;
	void clearExpired();
};
#endif
