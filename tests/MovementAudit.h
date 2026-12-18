#ifndef MOVEMENT_AUDIT_H
#define MOVEMENT_AUDIT_H

#include "Game.h"

class MovementAudit {
public:
	void run();

private:
	int checks_ = 0;
	void check(bool condition);
	void checkState(const Game& game);
	void testCosts();
	void testObstacles();
	void testLongGames();
};

#endif
