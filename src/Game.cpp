#include "Game.h"
#include "LevelFactory.h"
#include "GameRules.h"

#include <array>
#include <algorithm>
#include <random>

#include <limits>
#include <stdexcept>
#include <utility>

Game::Game() : Game(LevelFactory().create(), 0, std::random_device{}()) {}

Game::Game(GameField field, std::size_t playerIndex, unsigned int seed)
	: field_(std::move(field)), visibility_(field_.width(), field_.height()),
	generator_(seed), playerIndex_(playerIndex), remainingMovement_(field_.robot(playerIndex).speed()), battleStarted_(hasLivingEnemies()) {
	if (!field_.robot(playerIndex_).isAlive() || field_.robot(playerIndex_).team() != Robot::Team::Player) {
		throw std::invalid_argument("The player must control a living friendly robot");
	}
	field_.seed(seed);
	field_.selectPlayer(playerIndex_);
	field_.initializeEnemyAbilities();
	visibility_.update(field_, playerIndex_);
}

const GameField& Game::field() const { return field_; }
const VisibilityMap& Game::visibility() const { return visibility_; }
std::size_t Game::playerIndex() const { return playerIndex_; }
int Game::turn() const { return turn_; }
int Game::remainingMovement() const { return remainingMovement_; }

bool Game::hasLivingEnemies() const {
	for (std::size_t index = 0; index < field_.robotCount(); ++index) {
		const Robot& robot = field_.robot(index);
		if (robot.isAlive() && robot.team() != field_.robot(playerIndex_).team()) {
			return true;
		}
	}
	return false;
}

Game::Status Game::status() const {
	if (!field_.robot(playerIndex_).isAlive()) {
		return Status::Defeat;
	}
	if (hasLivingEnemies() || (!battleStarted_ && field_.factoryCount() > 0)) {
		return Status::Running;
	}
	return Status::Victory;
}

Game::Event Game::act(std::size_t index, int row, int column, int& budget) {
	if (!field_.contains(row, column) || !field_.cell(row, column).isPassable()) {
		return Event::Blocked;
	}
	const int occupant = field_.robotAt(row, column);
	if (occupant == -1) {
		if (field_.robot(index).isSlowed()) return Event::Blocked;
		if (field_.cell(row, column).movementCost() > budget) {
			return Event::NotEnoughMovement;
		}
		return field_.moveRobot(index, row, column, budget) ? Event::Moved : Event::Blocked;
	}
	switch (field_.interactRobots(index, static_cast<std::size_t>(occupant))) {
	case Robot::Interaction::Attack: return Event::Attacked;
	case Robot::Interaction::BlockedAttack: return Event::BlockedAttack;
	case Robot::Interaction::Kill: return Event::Killed;
	case Robot::Interaction::Heal: return Event::Healed;
	case Robot::Interaction::None: return Event::NoEffect;
	}
	return Event::NoEffect;
}

std::pair<int, int> Game::nextPosition(int row, int column) {
	const std::array<std::pair<int, int>, 4> directions{{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}};
	const auto direction = directions[generator_() % directions.size()];
	return {row + direction.first, column + direction.second};
}

void Game::runComputerTurns() {
	for (std::size_t index = 0; index < field_.robotCount(); ++index) {
		if (status() != Status::Running) {
			break;
		}
		if (index == playerIndex_ || !field_.robot(index).isAlive()) {
			continue;
		}
		useComputerAbilities(index);
		int budget = field_.robot(index).speed();
		while (budget > 0 && status() == Status::Running) {
			const auto current = field_.position(index);
			const auto next = nextPosition(current.first, current.second);
			const Event event = act(index, next.first, next.second, budget);
			if (event != Event::Moved) {
				break;
			}
		}
	}
}

void Game::finishTurn() {
	runComputerTurns();
	if (status() == Status::Running) {
		field_.advanceFactories();
		battleStarted_ = battleStarted_ || hasLivingEnemies();
	}
	for (std::size_t index = 0; index < field_.robotCount(); ++index) {
		field_.endRobotTurn(index);
		field_.restoreRobotEnergy(index, GameRules::energyPerTurn);
	}
	if (turn_ < std::numeric_limits<int>::max()) {
		++turn_;
	}
	remainingMovement_ = field_.robot(playerIndex_).speed();
	visibility_.update(field_, playerIndex_);
}

Game::Event Game::performAction(Action action) {
	if (status() != Status::Running) {
		throw std::logic_error("Game has already ended");
	}
	if (action == Action::EndTurn) {
		finishTurn();
		return Event::TurnEnded;
	}
	auto target = field_.position(playerIndex_);
	switch (action) {
	case Action::Up: --target.first; break;
	case Action::Down: ++target.first; break;
	case Action::Left: --target.second; break;
	case Action::Right: ++target.second; break;
	default: throw std::invalid_argument("Unknown action");
	}
	const Event event = act(playerIndex_, target.first, target.second, remainingMovement_);
	visibility_.update(field_, playerIndex_);
	if (event != Event::Moved || remainingMovement_ == 0) {
		finishTurn();
	}
	return event;
}

void Game::chooseInitialAbility(Ability::Kind kind) {
	if (field_.robot(playerIndex_).abilityCount() != 0) throw std::logic_error("Initial ability already selected");
	field_.learnAbility(playerIndex_, kind);
}
void Game::chooseRankAbility(Ability::Kind kind) { field_.chooseAbility(playerIndex_, kind); }
GameField::AbilityResult Game::useAbility(Ability::Kind kind, int row, int column) {
	if (status() != Status::Running) return GameField::AbilityResult::Inactive;
	const auto result = field_.useAbility(playerIndex_, kind, row, column);
	visibility_.update(field_, playerIndex_);
	return result;
}
bool Game::useItem(Inventory::Item item) {
	return status() == Status::Running && field_.useItem(playerIndex_, item);
}
void Game::useComputerAbilities(std::size_t index) {
	if (field_.robot(index).ability(Ability::Kind::Healing)) {
		while (field_.robot(index).health() < field_.robot(index).maximumHealth()) {
			if (field_.useAbility(index, Ability::Kind::Healing, 0, 0) != GameField::AbilityResult::Applied) break;
		}
	} else if (field_.robot(index).ability(Ability::Kind::Teleport)) {
		while (!field_.robot(index).isSlowed() && field_.robot(index).energy() >= field_.robot(index).ability(Ability::Kind::Teleport)->energyCost()) {
			std::vector<bool> occupied(static_cast<std::size_t>(field_.width() * field_.height()), false);
			for (std::size_t robot = 0; robot < field_.robotCount(); ++robot) {
				if (!field_.robot(robot).isAlive()) continue;
				const auto position = field_.position(robot);
				occupied[static_cast<std::size_t>(position.first * field_.width() + position.second)] = true;
			}
			std::vector<std::pair<int, int>> targets;
			const auto origin = field_.position(index);
			for (int row = std::max(0, origin.first - 5); row <= std::min(field_.height() - 1, origin.first + 5); ++row) {
				for (int column = std::max(0, origin.second - 5); column <= std::min(field_.width() - 1, origin.second + 5); ++column) {
					if (field_.cell(row, column).isPassable() && !occupied[static_cast<std::size_t>(row * field_.width() + column)])
						targets.emplace_back(row, column);
				}
			}
			if (targets.empty()) break;
			const auto target = targets[generator_() % targets.size()];
			if (field_.useAbility(index, Ability::Kind::Teleport, target.first, target.second) != GameField::AbilityResult::Applied) break;
		}
	}
}
