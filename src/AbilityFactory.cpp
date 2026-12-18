#include "AbilityFactory.h"
#include "AreaAbility.h"
#include "RangedAbility.h"
#include "HealingAbility.h"
#include "TeleportAbility.h"
#include <stdexcept>
std::shared_ptr<const Ability> AbilityFactory::create(Ability::Kind kind) const {
	switch (kind) {
	case Ability::Kind::Area: return std::make_shared<AreaAbility>();
	case Ability::Kind::Ranged: return std::make_shared<RangedAbility>();
	case Ability::Kind::Healing: return std::make_shared<HealingAbility>();
	case Ability::Kind::Teleport: return std::make_shared<TeleportAbility>();
	}
	throw std::invalid_argument("Unknown ability");
}
