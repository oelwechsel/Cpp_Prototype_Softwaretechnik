#include "Component.h"
#include "Entity.h"

void Component::Start()
{
}
void Component::Update(float _TimeDelta)
{
}
void Component::SetEntityPointer(Entity* _Carrier)
{ 
	m_Entity = _Carrier;
}