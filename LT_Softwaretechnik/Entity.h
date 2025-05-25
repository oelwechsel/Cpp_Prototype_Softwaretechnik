#pragma once

#include <iostream>
#include <stack>
#include <vector>
#include "SDL.h"
#include "Component.h"
#include "Command.h"

class Entity
{
private:

	std::vector<Component*> m_Components;


protected:
	std::string m_EntityName;
	int m_xPos = 0;
	int m_yPos = 0;

public:
	// Initialisierungsliste / Konstruktor
	Entity(const std::string& _name, const int _xPos, const int _yPos)
		: m_EntityName(_name), m_xPos(_xPos), m_yPos(_yPos) {}
	Entity() {}

	//Destruktor
	virtual ~Entity()
	{
		for (Component* c : m_Components) {
			delete c;
		}
		m_Components.clear();
	}

	// Component
	void AddComponent(Component& _AddMe);

	template <typename T> 
	T* GetComp()
	{
		for (Component* c : m_Components) {
			T* comp = dynamic_cast<T*>(c);
			if (comp != nullptr) {
				return comp;
			}
		}
		return nullptr;
	}

	template <typename T> 
	bool HasComponent() {
		for (Component* c : m_Components) {
			if (dynamic_cast<T*>(c) != nullptr) {
				return true;
			}
		}
		return false;
	}


	virtual void Update(const float _TimeDelta);
	virtual void const Render(SDL_Renderer* _renderer);


	// Getter / Setter
	inline const std::string GetEntityName()
	{
		return m_EntityName;
	}
	inline const int GetXPos() const
	{
		return m_xPos;
	}
	inline const int GetYPos() const
	{
		return m_yPos;
	}
	inline const void SetXPos(int _newXPos)
	{
		m_xPos = _newXPos;
	}
	inline const void SetYPos(int _newYPos)
	{
		m_yPos = _newYPos;
	}
};


