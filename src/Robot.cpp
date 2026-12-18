#include "Robot.h"
#include "AbilityFactory.h"
#include "Lab2Rules.h"

#include <algorithm>
#include <stdexcept>
#include <limits>

Robot::Robot(Team team) : team_(team) {
	if (team != Team::Player && team != Team::Enemy) {
		throw std::invalid_argument("Unknown robot team");
	}
}

Robot::Team Robot::team() const { return team_; }
int Robot::health() const { return health_; }
int Robot::maximumHealth() const { return maximumHealth_; }
int Robot::attack() const {
	const int bonus = statusValue(StatusEffect::Kind::AttackBoost) > 0 ? Lab2Rules::attackItem : 0;
	return attack_ + std::min(bonus, std::numeric_limits<int>::max() - attack_);
}
int Robot::energy() const { return energy_; }
int Robot::maximumEnergy() const { return maximumEnergy_; }
int Robot::experience() const { return experience_; }
int Robot::experienceToNextRank() const { return experienceToNextRank_; }
int Robot::rank() const { return rank_; }
int Robot::speed() const { return speed_; }
int Robot::visionRadius() const { return visionRadius_; }

void Robot::setSpeed(int value) {
	GameRules().requireRange(value, GameRules::minimumSpeed, GameRules::maximumSpeed, "Speed");
	speed_ = value;
}

void Robot::setVisionRadius(int value) {
	GameRules().requireRange(value, GameRules::minimumVisionRadius, GameRules::maximumVisionRadius, "Vision radius");
	visionRadius_ = value;
}

bool Robot::isAlive() const { return health_ > 0; }

void Robot::requireNonnegative(int amount) const {
	GameRules().requireRange(amount, 0, std::numeric_limits<int>::max(), "Amount");
}

void Robot::setHealth(int value) {
	GameRules().requireRange(value, 0, maximumHealth_, "Health");
	health_ = value;
}

void Robot::setMaximumHealth(int value) {
	GameRules().requireRange(value, 1, std::numeric_limits<int>::max(), "MaximumHealth");
	maximumHealth_ = value;
	health_ = std::min(health_, maximumHealth_);
}

void Robot::setAttack(int value) {
	requireNonnegative(value);
	attack_ = value;
}

void Robot::setMaximumEnergy(int value) {
	GameRules().requireRange(value, 1, std::numeric_limits<int>::max(), "MaximumEnergy");
	maximumEnergy_ = value;
	energy_ = std::min(energy_, maximumEnergy_);
}

void Robot::setExperienceToNextRank(int value) {
	GameRules().requireRange(value, experience_ + 1, std::numeric_limits<int>::max(), "Experience threshold");
	experienceToNextRank_ = value;
}

void Robot::takeDamage(int amount) {
	requireNonnegative(amount);
	health_ -= std::min(health_, statuses_.absorb(amount));
}

void Robot::heal(int amount) {
	requireNonnegative(amount);
	if (isAlive()) {
		health_ += std::min(maximumHealth_ - health_, amount);
	}
}

void Robot::setEnergy(int value) {
	GameRules().requireRange(value, 0, maximumEnergy_, "Energy");
	energy_ = value;
}

void Robot::restoreEnergy(int amount) {
	requireNonnegative(amount);
	if (isAlive()) {
		energy_ += std::min(maximumEnergy_ - energy_, amount);
	}
}

void Robot::promote(int ranks) {
	const int limit = std::numeric_limits<int>::max();
	if (ranks > limit - rank_ || ranks > (limit - maximumHealth_) / GameRules::healthPerRank ||
		ranks > (limit - attack_) / GameRules::attackPerRank || ranks > (limit - maximumEnergy_) / GameRules::energyPerRank) {
		throw std::overflow_error("Robot characteristics exceed the integer range");
	}
	if (playerControlled_) pendingChoices_ += ranks;
	rank_ += ranks;
	maximumHealth_ += GameRules::healthPerRank * ranks;
	health_ += GameRules::healthPerRank * ranks;
	attack_ += GameRules::attackPerRank * ranks;
	maximumEnergy_ += GameRules::energyPerRank * ranks;
	energy_ += GameRules::energyPerRank * ranks;
}

void Robot::gainExperience(int amount) {
	requireNonnegative(amount);
	if (!isAlive()) {
		return;
	}
	const long long total = static_cast<long long>(experience_) + amount;
	const long long rankCount = total / experienceToNextRank_;
	if (rankCount > std::numeric_limits<int>::max()) {
		throw std::overflow_error("Rank increase exceeds the integer range");
	}
	const int ranks = static_cast<int>(rankCount);
	promote(ranks);
	experience_ = static_cast<int>(total % experienceToNextRank_);
}

Robot::Interaction Robot::interact(Robot& other) {
	if (this == &other || !isAlive() || !other.isAlive()) {
		return Interaction::None;
	}
	if (team_ == other.team_) {
		if (other.health_ == other.maximumHealth_) {
			return Interaction::None;
		}
		other.heal(GameRules::healingAmount);
		return Interaction::Heal;
	}
	const int damage = attack();
	if (damage - other.statusValue(StatusEffect::Kind::Shield) >= other.health()) {
		gainExperience(GameRules::killExperience);
		other.takeDamage(damage);
		return Interaction::Kill;
	}
	const int previousHealth = other.health();
	other.takeDamage(damage);
	return other.health() < previousHealth ? Interaction::Attack : Interaction::BlockedAttack;
}

void Robot::addStatus(const StatusEffect& status) { if (isAlive()) statuses_.add(status, *this); }
int Robot::statusValue(StatusEffect::Kind kind) const { return statuses_.value(kind); }
void Robot::endTurn() { if (isAlive()) statuses_.endTurn(*this); }
bool Robot::isSlowed() const { return statusValue(StatusEffect::Kind::Slow) > 0; }
bool Robot::consumeOverload() { return statuses_.remove(StatusEffect::Kind::Overload); }
const Ability* Robot::ability(Ability::Kind kind) const {
	for (const auto& ability : abilities_) if (ability->kind() == kind) return ability.get();
	return nullptr;
}
std::size_t Robot::abilityCount() const { return abilities_.size(); }
void Robot::learnAbility(Ability::Kind kind) {
	if (ability(kind)) throw std::logic_error("Ability already learned");
	abilities_.push_back(AbilityFactory().create(kind));
}
void Robot::upgradeAbility(Ability::Kind kind) {
	for (auto& ability : abilities_) {
		if (ability->kind() == kind) { ability = ability->upgraded(); return; }
	}
	throw std::logic_error("Ability not learned");
}
int Robot::pendingChoices() const { return pendingChoices_; }
void Robot::chooseAbility(Ability::Kind kind) {
	if (!playerControlled_ || pendingChoices_ == 0) throw std::logic_error("No ability choice available");
	if (ability(kind)) upgradeAbility(kind); else learnAbility(kind);
	--pendingChoices_;
}
bool Robot::isPlayerControlled() const { return playerControlled_; }
void Robot::setPlayerControlled(bool value) {
	if (value && team_ != Team::Player) {
		throw std::logic_error("Enemy cannot be controlled by the player");
	}
	if (value) {
		if (!inventory_) inventory_.emplace();
	} else {
		inventory_.reset();
		pendingChoices_ = 0;
	}
	playerControlled_ = value;
}
bool Robot::hasInventory() const { return inventory_.has_value(); }
int Robot::itemCount(Inventory::Item item) const { return inventory_ ? inventory_->count(item) : 0; }
void Robot::receiveItem(Inventory::Item item) { if (inventory_) inventory_->add(item); }
bool Robot::useItem(Inventory::Item item) { return inventory_ && inventory_->use(item, *this); }
