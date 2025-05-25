#include "AttackComponent.h"

void AttackComponent::AttackCharacter(const Character& reciever, int damage)
{
    Character* character = dynamic_cast<Character*>(m_Entity);
    if (character != nullptr)
    {
        character->ReceiveDamage(damage);
    }
}

void AttackComponent::RevertDamageOnCharacter(const Character& reciever, int health)
{
    Character* character = dynamic_cast<Character*>(m_Entity);
    if (character != nullptr)
    {
        character->ReceiveHealth(health);
    }
}
