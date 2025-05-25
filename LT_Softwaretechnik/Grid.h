#pragma once
#include "Entity.h"
#include "GlobalVariables.h"
#include "Player.h"
#include "RenderComponent.h"

class Grid : public Entity
{
private:
	SDL_Color m_highlightColor = { 0, 0, 0, 255 };
	std::vector<std::vector<bool>> m_Cells;
public:
	Grid(const std::string& name) 
	{
		m_EntityName = name;

		m_Cells.resize(NUM_ROWS);
		for (int i = 0; i < NUM_ROWS; ++i) 
		{
			m_Cells[i].resize(NUM_COLS, false);
		}
	}
	~Grid() {}

	void const Render (SDL_Renderer* _renderer)override;

	void HighlightCell(int _cellXMouse, int _cellYMouse, int _cellXPlayer, int _cellYPlayer, Player& _player);
	
};

