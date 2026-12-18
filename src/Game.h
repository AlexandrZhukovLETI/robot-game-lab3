#ifndef GAME_H
#define GAME_H

#include "GameField.h"
#include "VisibilityMap.h"

#include <cstddef>
#include <random>
#include <utility>

class Game {
public:
	enum class Action { Up, Down, Left, Right, EndTurn };
	enum class Event { Moved, Blocked, Attacked, BlockedAttack, Killed, Healed, NoEffect, NotEnoughMovement, TurnEnded };
	enum class Status { Running, Victory, Defeat };
	Game();
	Game(GameField field, std::size_t playerIndex, unsigned int seed = 0);
	const GameField& field() const;
	const VisibilityMap& visibility() const;
	std::size_t playerIndex() const;
	int turn() const;
	int remainingMovement() const;
	Status status() const;
	Event performAction(Action action);
	void chooseInitialAbility(Ability::Kind kind);
	void chooseRankAbility(Ability::Kind kind);
	GameField::AbilityResult useAbility(Ability::Kind kind, int row = 0, int column = 0);
	bool useItem(Inventory::Item item);

private:
	GameField field_;
	VisibilityMap visibility_;
	std::mt19937 generator_;
	std::size_t playerIndex_;
	int turn_ = 0;
	int remainingMovement_;
	bool battleStarted_;
	bool hasLivingEnemies() const;
	std::pair<int, int> nextPosition(int row, int column);
	Event act(std::size_t index, int row, int column, int& budget);
	void runComputerTurns();
	void useComputerAbilities(std::size_t index);
	void finishTurn();
};

#endif
