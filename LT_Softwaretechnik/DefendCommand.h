#pragma once
#include "Command.h"
#include "Character.h"
#include "DefendComponent.h"
class DefendCommand : public Command
{
private:
    int m_damageAmount;
    Character* m_Character;
public:   
    
    DefendCommand(Character* charac, int dmg) : m_Character(charac), m_damageAmount(dmg) {}
    ~DefendCommand() {}
      
      void Execute() override 
      {
              m_Character->GetComp<DefendComponent>()->DefendAttackAndBuffYourself(*m_Character, m_damageAmount);
      }

      void Undo() override 
      {
              m_Character->GetComp<DefendComponent>()->ReceiveHealthWhenDefending(*m_Character, m_damageAmount);
      }
};

