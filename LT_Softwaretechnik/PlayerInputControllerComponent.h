#pragma once
#include "Component.h"
#include "SDL.h"
#include "GameManager.h"
#include "Entity.h"
#include "MoveComponent.h"
#include "MoveCommand.h"
#include "GlobalVariables.h"
#include "Player.h"
#include "AttackComponent.h"
#include "AttackCommand.h"
#include "AIControllerComponent.h"
#include "DefendComponent.h"
#include "DefendCommand.h"


class PlayerInputControllerComponent : public Component
{
public:
	PlayerInputControllerComponent() {}
	~PlayerInputControllerComponent() {}
	void Update(float _TimeDelta) override;
	void HandleInput(const SDL_Event event, const std::vector<Enemy1*>& _Enemies);
	inline Player* GetPlayer();
};

