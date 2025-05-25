#include "MoveComponent.h"
#include "iostream"
#include "Entity.h"
#include "GlobalVariables.h"


void MoveComponent::MoveEntity(int _x, int _y)
{
    m_Entity->SetXPos(m_Entity->GetXPos() + _x);
    m_Entity->SetYPos(m_Entity->GetYPos() + _y);
}
