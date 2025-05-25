#pragma once
#include "Character.h"
#include "MoveComponent.h"
#include "GlobalVariables.h"

// Bewegungsbefehl
class MoveCommand : public Command {
private:
    int m_deltaX, m_deltaY;
    Entity* m_Entity;
public:
    MoveCommand(Entity* _entity, int _dx, int _dy) : m_Entity(_entity), m_deltaX(_dx), m_deltaY(_dy) {}
    ~MoveCommand(){}

     void Execute() override 
     {
         if (m_Entity->GetXPos() <= CELL_SIZE / 2 && m_deltaX == -MoveSpeed) // linke Seite
         {
             m_deltaX = 0;
         }
         else if (m_Entity->GetXPos() >= SCREEN_WIDTH - CELL_SIZE / 2 && m_deltaX == MoveSpeed) // rechte Seite
         {
             m_deltaX = 0;
         }
         else if (m_Entity->GetYPos() <= -SCREEN_HEIGHT + CELL_SIZE / 2 && m_deltaY == -MoveSpeed) // untere Seite
         {
             m_deltaY = 0;
         }
         else if (m_Entity->GetYPos() >= -CELL_SIZE / 2 && m_deltaY == MoveSpeed) // obere Seite
         {
             m_deltaY = 0;
         }

         m_Entity->GetComp<MoveComponent>()->MoveEntity(m_deltaX, m_deltaY);
    }

     void Undo() override 
     {
         m_Entity->GetComp<MoveComponent>()->MoveEntity(-m_deltaX, -m_deltaY);
    }
};

