#pragma once
#include "Component.h"


class MoveComponent : public Component
{
public:
	~MoveComponent() {}
	void MoveEntity(int _x, int _y);
};

