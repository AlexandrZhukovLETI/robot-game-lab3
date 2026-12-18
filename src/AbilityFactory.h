#ifndef ABILITY_FACTORY_H
#define ABILITY_FACTORY_H
#include "Ability.h"
class AbilityFactory {
public:
	std::shared_ptr<const Ability> create(Ability::Kind kind) const;
};
#endif
