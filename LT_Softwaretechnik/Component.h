#pragma once
class Entity;


class Component
{
protected:
	Entity* m_Entity;
public:
	
	Component() : m_Entity(nullptr) {}

	virtual ~Component(){}
	

	virtual void Start();
	virtual void Update(float _TimeDelta);
	void SetEntityPointer(Entity* _Carrier);
};

