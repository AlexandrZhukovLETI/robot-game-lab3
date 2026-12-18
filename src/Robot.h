#ifndef ROBOT_H
#define ROBOT_H

#include "GameRules.h"
#include "Ability.h"
#include "StatusSet.h"
#include "Inventory.h"
#include <optional>
#include <vector>

class Robot {
public:
	enum class Team { Player, Enemy };
	enum class Interaction { None, Attack, BlockedAttack, Kill, Heal };

	explicit Robot(Team team);
	Team team() const;
	int health() const;
	int maximumHealth() const;
	int attack() const;
	int energy() const;
	int maximumEnergy() const;
	int experience() const;
	int experienceToNextRank() const;
	int rank() const;
	int speed() const;
	int visionRadius() const;
	void setSpeed(int value);
	void setVisionRadius(int value);
	bool isAlive() const;
	void setHealth(int value);
	void setMaximumHealth(int value);
	void setAttack(int value);
	void setMaximumEnergy(int value);
	void setExperienceToNextRank(int value);
	void takeDamage(int amount);
	void heal(int amount);
	void setEnergy(int value);
	void restoreEnergy(int amount);
	void gainExperience(int amount);
	Interaction interact(Robot& other);
	void addStatus(const StatusEffect& status);
	int statusValue(StatusEffect::Kind kind) const;
	void endTurn();
	bool isSlowed() const;
	bool consumeOverload();
	void learnAbility(Ability::Kind kind);
	void upgradeAbility(Ability::Kind kind);
	const Ability* ability(Ability::Kind kind) const;
	std::size_t abilityCount() const;
	int pendingChoices() const;
	void chooseAbility(Ability::Kind kind);
	bool isPlayerControlled() const;
	bool hasInventory() const;
	int itemCount(Inventory::Item item) const;
	void receiveItem(Inventory::Item item);
	bool useItem(Inventory::Item item);

private:
	friend class GameField;
	bool playerControlled_ = false;
	void setPlayerControlled(bool value);
	StatusSet statuses_;
	std::vector<std::shared_ptr<const Ability>> abilities_;
	std::optional<Inventory> inventory_;
	int pendingChoices_ = 0;
	Team team_;
	int health_ = GameRules::initialHealth;
	int maximumHealth_ = GameRules::initialHealth;
	int attack_ = GameRules::initialAttack;
	int energy_ = GameRules::initialEnergy;
	int maximumEnergy_ = GameRules::initialEnergy;
	int experience_ = 0;
	int experienceToNextRank_ = GameRules::initialExperienceThreshold;
	int rank_ = 1;
	int speed_ = GameRules::initialSpeed;
	int visionRadius_ = GameRules::initialVisionRadius;
	void promote(int ranks);
	void requireNonnegative(int amount) const;
};

#endif
