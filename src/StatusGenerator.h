#ifndef STATUS_GENERATOR_H
#define STATUS_GENERATOR_H
#include "GameField.h"
#include <random>
class StatusGenerator {
public:
	explicit StatusGenerator(unsigned int seed);
	void populate(GameField& field);
	std::unique_ptr<StatusEffect> create();
private:
	std::mt19937 generator_;
};
#endif
