#ifndef ABILITY_TYPE_H
#define ABILITY_TYPE_H

enum class AbilityType {
	AreaAttack,
	RangedAttack,
	Healing,
	Teleportation
};

struct AbilityReward {
	AbilityType abilityType = AbilityType::AreaAttack;
	bool addNewAbility = false;
	bool valid = false;
};

#endif
