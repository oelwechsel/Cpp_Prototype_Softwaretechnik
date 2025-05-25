#pragma once
#include "Component.h"
#include "Player.h"
#include "Enemy1.h"
#include "MoveCommand.h"
#include "AttackCommand.h"
#include "GlobalVariables.h"
#include "DefendCommand.h"
#include "StandStillCommand.h"

class AIControllerComponent : public Component
{
public:
	AIControllerComponent() {}
	~AIControllerComponent() {}
	
	void Update(float _TimeDelta) override;

	void HandleBehaviour(Player& player);

	inline Enemy1* GetEnemy();
	
};

