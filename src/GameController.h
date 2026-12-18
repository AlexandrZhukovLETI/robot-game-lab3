#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "ConsoleRenderer.h"
#include "Game.h"

#include <istream>
#include <ostream>

class GameController {
public:
	GameController(std::istream& input, std::ostream& output, Game game = Game());
	void run();

private:
	Game game_;
	std::istream& input_;
	std::ostream& output_;
	ConsoleRenderer renderer_;
	bool selectAbility(bool initial);
};

#endif
