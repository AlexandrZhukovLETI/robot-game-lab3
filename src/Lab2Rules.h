#ifndef LAB2_RULES_H
#define LAB2_RULES_H
#include <limits>

class Lab2Rules {
public:
	static constexpr int areaCost = 4;
	static constexpr int rangedCost = 3;
	static constexpr int healingCost = 3;
	static constexpr int teleportCost = 5;
	static constexpr int healingPower = 25;
	static constexpr int rangedDamage = 20;
	static constexpr int damageUpgrade = 10;
	static constexpr int healingUpgrade = 10;
	static constexpr int burningDamage = 5;
	static constexpr int burningTurns = 3;
	static constexpr int shieldPower = 15;
	static constexpr int healthItem = 30;
	static constexpr int energyItem = 6;
	static constexpr int attackItem = 10;
	static constexpr int attackTurns = 3;
	static constexpr int maximumAbilityLevel = std::numeric_limits<int>::max();
};

#endif
