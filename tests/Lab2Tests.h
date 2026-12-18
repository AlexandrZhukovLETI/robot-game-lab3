#ifndef LAB2_TESTS_H
#define LAB2_TESTS_H
#include <string>
class Lab2Tests {
public:
	void run();
private:
	int checks_ = 0;
	void check(bool condition, const std::string& message);
	void statuses();
	void abilities();
	void cellsAndInventory();
	void commandsAndGame();
	void randomGames();
	void regressions();
};
#endif
