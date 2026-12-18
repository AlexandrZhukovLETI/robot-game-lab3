#ifndef CONSOLE_RENDERER_H
#define CONSOLE_RENDERER_H

#include "Game.h"
#include <ostream>
#include <string>

class ConsoleRenderer {
public:
	explicit ConsoleRenderer(std::ostream& output, bool showDefaultKeys = true);
	void render(const Game& game);
	void showEvent(Game::Event event);
	void showAbilities(const Game& game);
	void showAbilityResult(GameField::AbilityResult result);
	void showTurnStarted(const Game& game);
	void showResult(Game::Status status);

private:
	std::ostream& output_;
	bool showDefaultKeys_;
	std::string symbol(const Game& game, int row, int column) const;
};

#endif
