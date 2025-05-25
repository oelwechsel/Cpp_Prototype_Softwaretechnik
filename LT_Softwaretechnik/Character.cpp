#include "Character.h"

void const Character::AddAndExecuteCommand(Command* cmd)
{
	cmd->Execute();
	m_CommandStack.push(cmd);
}

void const Character::UndoLastCommand()
{
	if (!m_CommandStack.empty()) 
	{
		Command* lastCommand = m_CommandStack.top();
		lastCommand->Undo();
		m_CommandStack.pop();
		delete lastCommand;
	}
	else 
	{
		std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
		std::cout << "Character: " << GetEntityName() << " Command Stack  is Empty!" << std::endl;
		std::cout << "No commands to undo." << std::endl;
		std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
	}
}

void Character::ReceiveDamage(int _damage)
{
	m_Health -= _damage;
	if (m_Health <= 0)
	{
		m_IsDead = true;
		std::cout << GetEntityName() << " died! " << std::endl;
	}
	else
	{
		std::cout << "Character: " << GetEntityName() << " health: " << m_Health << std::endl;
		std::cout << "Character: " << GetEntityName() << " damage Output: " << m_DamageOutput << std::endl;
		std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
	}
}

void Character::ReceiveHealth(int _health)
{
	m_Health += _health;
	if (m_Health > 0)
	{
		m_IsDead = false;
	}
	
	std::cout << "Character: " << GetEntityName() << " health: " << m_Health << std::endl;
	std::cout << "Character: " << GetEntityName() << " damage Output: " << m_DamageOutput << std::endl;
	std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
}


void Character::ReceiveDamageWhenDefending(int _damage, int _damageOutputPlayer)
{
	m_Health -= _damage /2;
	m_DamageOutput += 10;
	if (m_Health <= 0)
	{
		m_IsDead = true;
		std::cout << GetEntityName() << " died! " << std::endl;
	}
	else
	{
		std::cout << "Character: " << GetEntityName() << " health: " << m_Health << std::endl;
		std::cout << "Character: " << GetEntityName() << " damage Output: " << m_DamageOutput << std::endl;
		std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
	}
}

 void Character::ReceiveHealthWhenDefending(int _health, int _damageOutputPlayer)
{
	 m_Health += _health /2;
	 m_DamageOutput = _damageOutputPlayer;
	 if (m_DamageOutput > 20)
	 {
		 m_DamageOutput -= 10;
	 }
	 if (m_Health > 0)
	 {
		 m_IsDead = false;
	 }
	 std::cout << "Character: " << GetEntityName() << " health: " << m_Health << std::endl;
	 std::cout << "Character: " << GetEntityName() << " damage Output: " << m_DamageOutput << std::endl;
	 std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
}