#include "GameField.h"

#include <cstdlib>
#include <stdexcept>

GameField::GameField(int width, int height) : geometry_(width, height) {
	cells_.resize(geometry_.cellCount());
	robots_.reserve(cells_.size());
	positions_.reserve(cells_.size());
}

int GameField::width() const { return geometry_.width(); }
int GameField::height() const { return geometry_.height(); }
bool GameField::contains(int row, int column) const { return geometry_.contains(row, column); }

const Cell& GameField::cell(int row, int column) const {
	return cells_.at(geometry_.index(row, column));
}

void GameField::setPassable(int row, int column, bool passable) {
	const auto index = geometry_.index(row, column);
	if ((passable && factoryAt(row, column) != -1) || (!passable && robotAt(row, column) != -1)) {
		throw std::logic_error("Cannot block a robot cell or open a factory cell");
	}
	cells_[index].setPassable(passable);
}

void GameField::setMovementCost(int row, int column, int cost) {
	const auto index = geometry_.index(row, column);
	cells_[index].setMovementCost(cost);
}

std::size_t GameField::addRobot(const Robot& robot, int row, int column) {
	if (!cell(row, column).isPassable() || robotAt(row, column) != -1 || !robot.isAlive()) {
		throw std::invalid_argument("Robot needs a free passable cell and positive health");
	}
	Robot placed = robot;
	placed.setPlayerControlled(false);
	for (std::size_t index = 0; index < robots_.size(); ++index) {
		if (!robots_[index].isAlive() && (!playerIndex_ || index != *playerIndex_)) {
			robots_[index] = placed;
			positions_[index] = {row, column};
			return index;
		}
	}
	robots_.push_back(placed);
	try {
		positions_.emplace_back(row, column);
	} catch (...) {
		robots_.pop_back();
		throw;
	}
	return robots_.size() - 1;
}

std::size_t GameField::robotCount() const { return robots_.size(); }
Robot::Interaction GameField::interactRobots(std::size_t actor, std::size_t target) {
	const auto actorPosition = position(actor);
	const auto targetPosition = position(target);
	if (std::abs(actorPosition.first - targetPosition.first) +
		std::abs(actorPosition.second - targetPosition.second) != 1) {
		throw std::invalid_argument("Interaction requires adjacent cells");
	}
	return robots_.at(actor).interact(robots_.at(target));
}

void GameField::restoreRobotEnergy(std::size_t index, int amount) {
	robots_.at(index).restoreEnergy(amount);
}
const Robot& GameField::robot(std::size_t index) const { return robots_.at(index); }
std::pair<int, int> GameField::position(std::size_t index) const { return positions_.at(index); }

int GameField::robotAt(int row, int column) const {
	geometry_.index(row, column);
	for (std::size_t index = 0; index < robots_.size(); ++index) {
		if (robots_[index].isAlive() && positions_[index] == std::make_pair(row, column)) {
			return static_cast<int>(index);
		}
	}
	return -1;
}

bool GameField::moveRobot(std::size_t index, int row, int column, int& remainingMovement) {
	const auto current = position(index);
	if (remainingMovement < 0 || remainingMovement > robot(index).speed()) {
		throw std::invalid_argument("Invalid remaining movement");
	}
	if (!robot(index).isAlive() || robot(index).isSlowed() || !contains(row, column)) {
		return false;
	}
	if (std::abs(row - current.first) + std::abs(column - current.second) != 1 ||
		!cell(row, column).isPassable() || robotAt(row, column) != -1 ||
		cell(row, column).movementCost() > remainingMovement) {
		return false;
	}
	positions_[index] = {row, column};
	remainingMovement -= cell(row, column).movementCost();
	cells_[geometry_.index(row, column)].enter(robots_.at(index), generator_);
	return true;
}

void GameField::addFactory(const RobotFactory& factory) {
	if (!contains(factory.row(), factory.column()) ||
		!contains(factory.row() + 1, factory.column() + 1)) {
		throw std::invalid_argument("The entire 2 by 2 factory must fit inside the field");
	}
	for (int row = factory.row(); row <= factory.row() + 1; ++row) {
		for (int column = factory.column(); column <= factory.column() + 1; ++column) {
			if (!cell(row, column).isPassable() || robotAt(row, column) != -1 || factoryAt(row, column) != -1) {
				throw std::invalid_argument("Factory cells must be free and passable");
			}
		}
	}
	factories_.push_back(factory);
	for (int row = factory.row(); row <= factory.row() + 1; ++row) {
		for (int column = factory.column(); column <= factory.column() + 1; ++column) {
			const auto index = geometry_.index(row, column);
			cells_[index].setPassable(false);
		}
	}
}

std::size_t GameField::factoryCount() const { return factories_.size(); }
const RobotFactory& GameField::factory(std::size_t index) const { return factories_.at(index); }

int GameField::factoryAt(int row, int column) const {
	geometry_.index(row, column);
	for (std::size_t index = 0; index < factories_.size(); ++index) {
		if (factories_[index].occupies(row, column)) {
			return static_cast<int>(index);
		}
	}
	return -1;
}

void GameField::advanceFactories() {
	for (RobotFactory& factory : factories_) {
		if (!factory.advanceTurn()) {
			continue;
		}
		for (const auto& position : factory.adjacentCells()) {
			const auto [row, column] = position;
			if (contains(row, column) && cell(row, column).isPassable() && robotAt(row, column) == -1) {
				Robot spawned = factory.createRobot();
				if (spawned.abilityCount() == 0) spawned.learnAbility(generator_() % 2 == 0 ? Ability::Kind::Healing : Ability::Kind::Teleport);
				addRobot(spawned, row, column);
				break;
			}
		}
	}
}

void GameField::seed(unsigned int seed) { generator_.seed(seed); }
int GameField::distance(int fromRow, int fromColumn, int toRow, int toColumn) const {
	geometry_.index(fromRow, fromColumn);
	geometry_.index(toRow, toColumn);
	return std::max(std::abs(fromRow - toRow), std::abs(fromColumn - toColumn));
}
void GameField::addCellStatus(int row, int column, const StatusEffect& status) { cells_.at(geometry_.index(row, column)).addStatus(status); }
void GameField::addRobotStatus(std::size_t index, const StatusEffect& status) { robots_.at(index).addStatus(status); }
void GameField::healRobot(std::size_t index, int amount) { robots_.at(index).heal(amount); }
void GameField::damageRobot(std::size_t actor, std::size_t target, int amount) {
	Robot& attacker = robots_.at(actor);
	Robot& victim = robots_.at(target);
	if (!attacker.isAlive() || !victim.isAlive()) return;
	if (amount < 0) throw std::invalid_argument("Damage cannot be negative");
	if (amount - victim.statusValue(StatusEffect::Kind::Shield) >= victim.health() && attacker.team() != victim.team())
		attacker.gainExperience(GameRules::killExperience);
	victim.takeDamage(amount);
}
bool GameField::teleportRobot(std::size_t index, int row, int column) {
	if (!robot(index).isAlive() || robot(index).isSlowed() || !contains(row, column) ||
		!cell(row, column).isPassable() || robotAt(row, column) != -1) return false;
	positions_.at(index) = {row, column};
	cells_.at(geometry_.index(row, column)).enter(robots_.at(index), generator_);
	return true;
}
void GameField::endRobotTurn(std::size_t index) { robots_.at(index).endTurn(); }
void GameField::selectPlayer(std::size_t index) {
	Robot& player = robots_.at(index);
	if (!player.isAlive() || player.team() != Robot::Team::Player) {
		throw std::invalid_argument("Player must be a living friendly robot");
	}
	if (playerIndex_ && *playerIndex_ != index) {
		throw std::logic_error("The field already has a controlled robot");
	}
	player.setPlayerControlled(true);
	playerIndex_ = index;
}
void GameField::learnAbility(std::size_t index, Ability::Kind kind) { robots_.at(index).learnAbility(kind); }
void GameField::chooseAbility(std::size_t index, Ability::Kind kind) { robots_.at(index).chooseAbility(kind); }
void GameField::initializeEnemyAbilities() {
	for (auto& robot : robots_) {
		if (robot.team() == Robot::Team::Enemy && robot.abilityCount() == 0)
			robot.learnAbility(generator_() % 2 == 0 ? Ability::Kind::Healing : Ability::Kind::Teleport);
	}
}
GameField::AbilityResult GameField::useAbility(std::size_t actor, Ability::Kind kind, int row, int column) {
	Robot& robot = robots_.at(actor);
	if (!robot.isAlive()) return AbilityResult::Inactive;
	const Ability* ability = robot.ability(kind);
	if (!ability) return AbilityResult::Unknown;
	if (robot.consumeOverload()) return AbilityResult::Overloaded;
	if (!ability->canApply(*this, actor, row, column)) return AbilityResult::InvalidTarget;
	if (robot.energy() < ability->energyCost()) return AbilityResult::NoEnergy;
	robot.setEnergy(robot.energy() - ability->energyCost());
	ability->apply(*this, actor, row, column);
	return AbilityResult::Applied;
}
bool GameField::useItem(std::size_t index, Inventory::Item item) { return robots_.at(index).useItem(item); }

void GameField::transferPlayer(std::size_t index, Robot player) {
	if (!player.isAlive() || !player.isPlayerControlled()) throw std::logic_error("Invalid player");
	player.setEnergy(GameRules::levelPlayerStartingEnergy);
	player.statuses_ = StatusSet();
	selectPlayer(index);
	robots_.at(index) = std::move(player);
}
