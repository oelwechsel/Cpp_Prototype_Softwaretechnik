#pragma once
#include "Character.h"
#include "RenderComponent.h"
class Enemy1 : public Character
{
public:
	
	Enemy1(const std::string& name, const int xPos, const int yPos, const int health, const int damageOutput)
		: Character(name, xPos, yPos, health, damageOutput) {}

	~Enemy1(){}

	void const Render(SDL_Renderer* _renderer) override;
};

