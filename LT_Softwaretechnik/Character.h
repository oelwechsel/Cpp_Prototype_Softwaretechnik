#pragma once
#include "Entity.h"
class Character : public Entity
{

private:
	std::stack<Command*> m_CommandStack;

protected:
	int m_Health;
	int m_DamageOutput;
	bool m_IsDead;

public:
	// Initialisierungsliste
	Character(const std::string& _name, const int _xPos, const int _yPos, const int _health, const int _damageOutput)
		: Entity(_name, _xPos, _yPos), m_Health(_health), m_DamageOutput(_damageOutput), m_IsDead(false) {}

	//Destruktor
	virtual ~Character()
	{
		while (!m_CommandStack.empty())
		{
			Command* cmd = m_CommandStack.top();
			m_CommandStack.pop();
			delete cmd;
		}
	}
	//Command
	void const AddAndExecuteCommand(Command* cmd);
	void const UndoLastCommand();
	// Damage
	void ReceiveDamage(int _damage);
	void ReceiveHealth(int _health);
	//DefendingDamage
	void ReceiveDamageWhenDefending(int _damage, int _damageOutputPlayer);
	void ReceiveHealthWhenDefending(int _health, int _damageOutputPlayer);

	//Getter / Setter
	inline const bool GetIsDead() const
	{
		return m_IsDead;
	}
	inline const int GetHealth() const
	{
		return m_Health;
	}
	inline const int GetDamageOutput() const
	{
		return m_DamageOutput;
	}
	inline void SetDamageOutput(int _newDamageOutput)
	{
		m_DamageOutput = _newDamageOutput;
	}

};

