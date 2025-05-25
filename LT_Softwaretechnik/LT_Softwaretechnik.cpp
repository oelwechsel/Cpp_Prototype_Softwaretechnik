#pragma once
#include <iostream>
#include "SDL.h"
#include "GameManager.h"
#include "stack"
#include "Entity.h"
#include "Component.h"
#include "Player.h"
#include "MoveCommand.h"
#include "PlayerInputControllerComponent.h"
#include "RenderComponent.h"
#include "GlobalVariables.h"
#include "Grid.h"
#include "Enemy1.h"
#include "AttackComponent.h"
#include "AIControllerComponent.h"
#include "DefendComponent.h"


 GameManager* gameManager = new GameManager();;

int main(int argc, char* argv[])
{
	gameManager->Initialize("LeosGame", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT);

	Grid* myGrid = new Grid("Grid");
	Player* myPlayer = new Player("Leo", 120, -680, 100, 20); // Keine Translate Funktion in SDL2
	Enemy1* FirstEnemy = new Enemy1("FINAA", 200, -280, 100, 10);
	Enemy1* SecondEnemy = new Enemy1("Christoph :)", 600, -120, 80, 10);

	// Components können nicht zwei mal geaddet werden.
	myGrid->AddComponent(*(new RenderComponent(gameManager->m_Renderer)));
	
	myPlayer->AddComponent(*(new MoveComponent));
	myPlayer->AddComponent(*(new PlayerInputControllerComponent)); 
	myPlayer->AddComponent(*(new RenderComponent(gameManager->m_Renderer)));
	myPlayer->AddComponent(*(new AttackComponent));
	myPlayer->AddComponent(*(new DefendComponent));

	FirstEnemy->AddComponent(*(new MoveComponent));
	FirstEnemy->AddComponent(*(new RenderComponent(gameManager->m_Renderer)));
	FirstEnemy->AddComponent(*(new AttackComponent));
	FirstEnemy->AddComponent(*(new AIControllerComponent));

	SecondEnemy->AddComponent(*(new MoveComponent));
	SecondEnemy->AddComponent(*(new RenderComponent(gameManager->m_Renderer)));
	SecondEnemy->AddComponent(*(new AttackComponent));
	SecondEnemy->AddComponent(*(new AIControllerComponent));
	

	int prevTick = 0;


	gameManager->AddEntityToGame(myGrid);
	gameManager->AddEntityToGame(myPlayer);
	gameManager->AddEntityToGame(FirstEnemy);
	gameManager->AddEntityToGame(SecondEnemy);

	gameManager->AddEnemy(FirstEnemy);
	gameManager->AddEnemy(SecondEnemy);
	

	while (gameManager->Running())
	{
		float fTimeDelta = gameManager->WaitForNextFrameAndReturnDeltaTime(prevTick);

		gameManager->HandleSDLEvent();
		gameManager->Update(fTimeDelta);
		gameManager->Render();
	 
	}

	gameManager->CleanUp();
	delete gameManager;

	
	return 0;
	
}


