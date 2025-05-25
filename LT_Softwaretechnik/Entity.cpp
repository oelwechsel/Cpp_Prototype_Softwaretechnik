#include "Entity.h"



void Entity::AddComponent(Component& _AddMe)
{
    // Überprüfen, ob eine Komponente des gleichen Typs bereits vorhanden ist
    for (const Component* c : m_Components)
    {
        if (typeid(*c) == typeid(_AddMe))
        {
            // Komponente des gleichen Typs bereits vorhanden
            std::cout << "Cannot add " << typeid(_AddMe).name() << " component. Component of the same type already exists.\n";
            return;
        }
    }

    // Hinzufügen der Komponente und Einstellen des Zeigers auf das aktuelle Entity
    m_Components.push_back(&_AddMe);
    _AddMe.SetEntityPointer(this);
}



void Entity::Update(const float _TimeDelta)
{
	for (Component* c : m_Components)
	{
		c->Update(_TimeDelta);
	}
}
void const Entity::Render(SDL_Renderer* _renderer)
{
	std::cout << "Render" << std::endl;
}






