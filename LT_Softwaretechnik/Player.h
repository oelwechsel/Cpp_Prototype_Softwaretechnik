#pragma once
#include "Character.h"

enum class PlayerMode 
{
    E_AttackMode,
    E_MoveMode,
    E_DefenseMode
};

class Player : public Character 
{
public:

    PlayerMode m_Mode;
    
    Player(const std::string& name, const int xPos, const int yPos, const int health, const int damageOutput)
        : Character(name, xPos, yPos, health, damageOutput), m_Mode(PlayerMode::E_MoveMode) {}
    ~Player() {}
        
    void const Render(SDL_Renderer* _renderer)override;
};



