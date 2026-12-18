#ifndef LEVEL_FACTORY_H
#define LEVEL_FACTORY_H

#include "GameField.h"

class LevelFactory {
public:
	GameField create() const;
};

#endif
