#include "Enemy1.h"


void const Enemy1::Render(SDL_Renderer* _renderer)
{
	if (!m_IsDead)
	{
		if (this->HasComponent<RenderComponent>())
		{
			// Basisposition für den Hauptkörper des Gegners
			int baseX = m_xPos;
			int baseY = m_yPos - 10;

			// Körperdetails
			this->GetComp<RenderComponent>()->RenderRect(baseX, baseY, 40, 20, 40, 30, 20, 255, true);

			// Kopf
			int headWidth = 15;
			int headHeight = 15;
			this->GetComp<RenderComponent>()->RenderRect(baseX - 15, baseY + 5, headWidth, headHeight, 40, 30, 20, 255, true);

			// Augen
			int eyeRadius = 2;
			this->GetComp<RenderComponent>()->RenderCircle(baseX - 13, baseY + 2, eyeRadius, 255, 255, 255, 255, true);
			this->GetComp<RenderComponent>()->RenderCircle(baseX - 23, baseY + 2, eyeRadius, 255, 255, 255, 255, true);

			// Maul
			this->GetComp<RenderComponent>()->RenderRect(baseX - 23, baseY - 3, 6, 3, 40, 30, 20, 255, true);

			// Zähne
			int toothWidth = 1;
			int toothHeight = 2;
			this->GetComp<RenderComponent>()->RenderRect(baseX - 23, baseY - 3, toothWidth, toothHeight, 255, 255, 255, 255, true);
			this->GetComp<RenderComponent>()->RenderRect(baseX - 19, baseY - 3, toothWidth, toothHeight, 255, 255, 255, 255, true);
			this->GetComp<RenderComponent>()->RenderRect(baseX - 15, baseY - 3, toothWidth, toothHeight, 255, 255, 255, 255, true);

			// Augenbrauen
			this->GetComp<RenderComponent>()->RenderLine(baseX - 14, baseY + 7, baseX - 17, baseY + 5, 0, 0, 0, 255);
			this->GetComp<RenderComponent>()->RenderLine(baseX - 24, baseY + 5, baseX - 27, baseY + 7, 0, 0, 0, 255);

			// Nase
			this->GetComp<RenderComponent>()->RenderCircle(baseX - 20, baseY - 20, 1, 0, 0, 0, 255, true);

			// Schwanz 
			const int tailLength = 30; // Länge des Schwanzes
			const int numSegments = 6; // Anzahl der Segmente im Schwanz
			const int segmentLength = tailLength / numSegments; // Länge jedes Segments

			// Startposition des Schwanzes
			int startX = baseX + 20;
			int startY = baseY;

			// Zeichne den Schwanz als eine Reihe von verbundenen Linien
			for (int i = 0; i < numSegments; ++i) {
				// Berechne die Endposition des aktuellen Segments
				int endX = (i % 2 == 0) ? startX + 10 : startX - 10;
				int endY = startY + segmentLength; // Spiegele die y-Koordinate nach oben

				// Zeichne die Linie vom aktuellen Punkt zum Endpunkt des Segments
				this->GetComp<RenderComponent>()->RenderLine(startX, startY, endX, endY, 40, 30, 20, 255);

				// Aktualisiere die Startposition für das nächste Segment
				startX = endX;
				startY = endY;
			}



			// Flügel
			this->GetComp<RenderComponent>()->RenderLine(baseX - 5, baseY + 10, baseX - 20, baseY - 5, 40, 30, 20, 255);
			this->GetComp<RenderComponent>()->RenderLine(baseX - 20, baseY - 5, baseX - 5, baseY - 10, 40, 30, 20, 255);
			this->GetComp<RenderComponent>()->RenderLine(baseX - 5, baseY - 10, baseX + 10, baseY + 5, 40, 30, 20, 255);

			// Stacheln am Rücken
			for (int i = 0; i < 5; ++i) {
				this->GetComp<RenderComponent>()->RenderRect(baseX - 3 + i * 3, baseY - 10, 2, 5, 0, 0, 0, 255, true);
			}

			// Pfeile in diagonale Richtungen
			int arrowSize = 5; // Größe der Pfeile
			// Pfeil nach oben rechts
			this->GetComp<RenderComponent>()->RenderLine(baseX, baseY, baseX + arrowSize, baseY - arrowSize, 0, 0, 0, 255);
			this->GetComp<RenderComponent>()->RenderLine(baseX, baseY, baseX - arrowSize, baseY - arrowSize, 0, 0, 0, 255);
			// Pfeil nach unten rechts
			this->GetComp<RenderComponent>()->RenderLine(baseX, baseY, baseX + arrowSize, baseY + arrowSize, 0, 0, 0, 255);
			this->GetComp<RenderComponent>()->RenderLine(baseX, baseY, baseX - arrowSize, baseY + arrowSize, 0, 0, 0, 255);
			// Pfeil nach unten links
			this->GetComp<RenderComponent>()->RenderLine(baseX, baseY, baseX - arrowSize, baseY + arrowSize, 0, 0, 0, 255);
			this->GetComp<RenderComponent>()->RenderLine(baseX, baseY, baseX - arrowSize, baseY - arrowSize, 0, 0, 0, 255);
			// Pfeil nach oben links
			this->GetComp<RenderComponent>()->RenderLine(baseX, baseY, baseX + arrowSize, baseY - arrowSize, 0, 0, 0, 255);
			this->GetComp<RenderComponent>()->RenderLine(baseX, baseY, baseX + arrowSize, baseY + arrowSize, 0, 0, 0, 255);


			// Quadrat in diagonalen Richtungen (40 Pixel entfernt von baseX und baseY)
			int squareOffset = 40; // Abstand der Quadrate von baseX und baseY
			int squareSize = 10; // Größe der Quadrate
			int yOffset = -10; // Verschiebung nach oben

			// Quadrat oben rechts
			this->GetComp<RenderComponent>()->RenderRect(baseX + squareOffset, baseY - squareOffset - yOffset, squareSize, squareSize, 255, 0, 0, 255, true);
			// Diagonale Linie für Quadrat oben rechts
			this->GetComp<RenderComponent>()->RenderLine(baseX + squareOffset, baseY - squareOffset - yOffset, baseX + squareOffset + squareSize, baseY - squareOffset - yOffset - squareSize, 255, 0, 0, 255);

			// Quadrat oben links
			this->GetComp<RenderComponent>()->RenderRect(baseX - squareOffset, baseY - squareOffset - yOffset, squareSize, squareSize, 255, 0, 0, 255, true);
			// Diagonale Linie für Quadrat oben links (nach unten links)
			this->GetComp<RenderComponent>()->RenderLine(baseX - squareOffset, baseY - squareOffset - yOffset, baseX - squareOffset - squareSize, baseY - squareOffset - yOffset - squareSize, 255, 0, 0, 255);

			// Quadrat unten rechts
			this->GetComp<RenderComponent>()->RenderRect(baseX + squareOffset, baseY + squareOffset - yOffset, squareSize, squareSize, 255, 0, 0, 255, true);
			// Diagonale Linie für Quadrat unten rechts
			this->GetComp<RenderComponent>()->RenderLine(baseX + squareOffset, baseY + squareOffset - yOffset, baseX + squareOffset + squareSize, baseY + squareOffset - yOffset + squareSize, 255, 0, 0, 255);

			// Quadrat unten links
			this->GetComp<RenderComponent>()->RenderRect(baseX - squareOffset, baseY + squareOffset - yOffset, squareSize, squareSize, 255, 0, 0, 255, true);
			// Diagonale Linie für Quadrat unten links
			this->GetComp<RenderComponent>()->RenderLine(baseX - squareOffset, baseY + squareOffset - yOffset, baseX - squareOffset - squareSize, baseY + squareOffset - yOffset + squareSize, 255, 0, 0, 255);
		}
		else
		{
			std::cout << "Character: " << GetEntityName() << " does not have a RenderComponent. Cannot render." << std::endl;
		}
	}
}



