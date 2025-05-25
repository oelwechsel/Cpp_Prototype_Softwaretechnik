#include "Player.h"
#include "RenderComponent.h"

void const Player::Render(SDL_Renderer* _renderer)
{
	if (!m_IsDead) // Rendere nur wenn Spieler am Leben
	{
		if (this->HasComponent<RenderComponent>())
		{
			// Basisposition für den Spielercharakter zum Rendern
			int baseX = m_xPos + 7;
			int baseY = m_yPos;

			// Körper
			int bodyWidth = 20;
			int bodyHeight = 30;
			this->GetComp<RenderComponent>()->RenderRect(baseX - bodyWidth / 2, baseY - bodyHeight / 2, bodyWidth, bodyHeight, 0, 200, 0, 255, true);

			// Klinge
			this->GetComp<RenderComponent>()->RenderLine(baseX - 5, baseY + 5, baseX - 25, baseY - 15, 200, 200, 200, 255);
			this->GetComp<RenderComponent>()->RenderLine(baseX - 4, baseY + 5, baseX - 24, baseY - 15, 200, 200, 200, 255);
			this->GetComp<RenderComponent>()->RenderLine(baseX - 5, baseY + 6, baseX - 25, baseY - 14, 200, 200, 200, 255);
			// Griff
			this->GetComp<RenderComponent>()->RenderRect(baseX - 25, baseY - 20, 20, 5, 100, 100, 100, 255, true);

			// Kopf
			int headRadius = 12;
			this->GetComp<RenderComponent>()->RenderCircle(baseX - 10, baseY + bodyHeight / 2 - headRadius, headRadius, 200, 200, 0, 255, true);

			// Augen
			int eyeRadius = 3;
			this->GetComp<RenderComponent>()->RenderCircle(baseX - 3, baseY + bodyHeight / 2 - headRadius + 3, eyeRadius, 0, 0, 0, 255, true);
			this->GetComp<RenderComponent>()->RenderCircle(baseX + 3, baseY + bodyHeight / 2 - headRadius + 3, eyeRadius, 0, 0, 0, 255, true);


			// Hut
			this->GetComp<RenderComponent>()->RenderRect(baseX - 7, baseY - bodyHeight / 2 + headRadius + 20, 14, 5, 0, 0, 255, 255, true); 
			this->GetComp<RenderComponent>()->RenderRect(baseX - 12, baseY - bodyHeight / 2 + headRadius + 15, 24, 5, 0, 0, 255, 255, true); 
		}
		else
		{
			std::cout << "Character: " << GetEntityName() << " does not have a RenderComponent. Cannot render." << std::endl;
		}
	}
}










