#ifndef INVENTORY_H
#define INVENTORY_H
#include <array>
class Robot;
class Inventory {
public:
	enum class Item { Health, Energy, Attack };
	int count(Item item) const;
	void add(Item item);
	bool use(Item item, Robot& robot);
private:
	std::array<int, 3> counts_{};
	std::size_t index(Item item) const;
};
#endif
