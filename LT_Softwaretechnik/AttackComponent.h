#pragma once
#include "Component.h"
#include "Character.h"
class AttackComponent : public Component
{
public:
	~AttackComponent() {}
	void AttackCharacter(const Character& reciever, int damage);
	void RevertDamageOnCharacter(const Character& reciever, int health);
};

