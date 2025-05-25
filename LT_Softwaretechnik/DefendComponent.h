#pragma once
#include "Component.h"
#include "Character.h"
#include "Player.h"
class DefendComponent : public Component
{
public:
	~DefendComponent() {}
	void DefendAttackAndBuffYourself(const Character& player, int damage);
	void ReceiveHealthWhenDefending(const Character& player, int health);

};

