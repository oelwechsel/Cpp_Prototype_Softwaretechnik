#pragma once
#include "SDL.h"
#include <iostream>
#include "vector"
#include "Entity.h"
#include "PlayerInputControllerComponent.h"
#include "Enemy1.h"
#include "Grid.h"


#define TICK_INTERVAL 16

class GameManager
{

private:
	bool m_IsRunning;
	SDL_Window* m_Window;
	
	
	
public:
	std::vector<Entity*> m_Entities;
	std::vector<Enemy1*> m_Enemies;
	SDL_Renderer* m_Renderer;
	GameManager() : m_IsRunning(false), m_Window(nullptr), m_Renderer(nullptr) {}

	~GameManager()
	{
		// Doppelt gemoppelt :) 
		for (Entity* entity : m_Entities)
		{
			delete entity;
		}
		for (Enemy1* enemy : m_Enemies)
		{
			delete enemy;
		}

		m_Enemies.clear(); 
		m_Entities.clear();
		std::cout << "Game Manager Destroyed!..." << std::endl;
	}

	void Initialize(const char* _gameName, int _xPos, int _yPos, int _width, int _height);
	float WaitForNextFrameAndReturnDeltaTime(int& prevTick);

	void AddEntityToGame(Entity* _entity);
	void AddEnemy(Enemy1* _enemy);

	void HandleSDLEvent();
	void Update(float _TimeDelta);
	void Render();
	void CleanUp();

	bool Running() const;

};


