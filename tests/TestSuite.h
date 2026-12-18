#ifndef TEST_SUITE_H
#define TEST_SUITE_H

class TestSuite {
public:
	int run();

private:
	int checks_ = 0;
	void check(bool condition);
	void testRules();
	void testRobot();
	void testField();
	void testGame();
	void testInput();
	void testVisibility();
	void testComputer();
	void testController();
	void testFactories();
};

#endif
