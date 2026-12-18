#ifndef GAME_RULES_H
#define GAME_RULES_H

#include <string>

class GameRules {
public:
	static constexpr int minimumFieldSize = 5;
	static constexpr int maximumFieldSize = 30;
	static constexpr int minimumMovementCost = 1;
	static constexpr int maximumMovementCost = 9;
	static constexpr int minimumSpeed = 1;
	static constexpr int maximumSpeed = 30;
	static constexpr int minimumVisionRadius = 1;
	static constexpr int maximumVisionRadius = 60;
	static constexpr int initialHealth = 100;
	static constexpr int initialEnergy = 10;
	static constexpr int initialAttack = 14;
	static constexpr int initialExperienceThreshold = 50;
	static constexpr int initialSpeed = 4;
	static constexpr int initialVisionRadius = 3;
	static constexpr int healingAmount = 15;
	static constexpr int killExperience = 25;
	static constexpr int energyPerTurn = 2;
	static constexpr int healthPerRank = 20;
	static constexpr int attackPerRank = 3;
	static constexpr int energyPerRank = 2;
	static constexpr int levelWidth = 10;
	static constexpr int levelHeight = 8;
	static constexpr int levelStartingEnergy = 4;
	static constexpr int levelPlayerStartingEnergy = 5;
	static constexpr int levelPlayerVision = 2;
	static constexpr int levelEnemyHealth = 40;
	static constexpr int levelEnemySpeed = 2;
	static constexpr int levelSpawnInterval = 5;
	int checkedIncrease(int value, int amount) const;
	void requireRange(int value, int minimum, int maximum, const std::string& name) const;
};

#endif
