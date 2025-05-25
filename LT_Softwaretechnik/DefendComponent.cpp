#include "DefendComponent.h"

void DefendComponent::DefendAttackAndBuffYourself(const Character& player, int damage)
{
    Character* character = dynamic_cast<Character*>(m_Entity);
    if (character != nullptr)
    {
        character->ReceiveDamageWhenDefending(damage, character->GetDamageOutput());
    }
}

void DefendComponent::ReceiveHealthWhenDefending(const Character& player, int health)
{
    Character* character = dynamic_cast<Character*>(m_Entity);
    if (character != nullptr)
    {
        character->ReceiveHealthWhenDefending(health, character->GetDamageOutput());
    }
}