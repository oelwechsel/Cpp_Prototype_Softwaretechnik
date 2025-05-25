#pragma once
#include "Command.h"
#include "Entity.h"
#include "Character.h"
#include "AttackComponent.h"

class AttackCommand : public Command
{
private:
    int m_damageAmount;
    Character* m_Character;
public:    
    AttackCommand(Character* charac,int dmg) : m_Character(charac), m_damageAmount(dmg){}
    ~AttackCommand() {}
    

    void Execute() override 
    {
        m_Character->GetComp<AttackComponent>()->AttackCharacter(*m_Character, m_damageAmount);
    }

    void Undo() override 
    {
        m_Character->GetComp<AttackComponent>()->RevertDamageOnCharacter(*m_Character,m_damageAmount);
    }
};

