#include "GameManager.h"



void GameManager::Initialize(const char* _gameName, int _xPos, int _yPos, int _width, int _height)
{
	if (SDL_Init(SDL_INIT_EVERYTHING) == 0)
	{
		std::cout << "SDL Initialized!..." << std::endl;

		m_Window = SDL_CreateWindow(_gameName, _xPos, _yPos, _width, _height, 0);
		if (m_Window)
		{
			std::cout << "Window Created!..." << std::endl;
		}
		m_Renderer = SDL_CreateRenderer(m_Window, -1, 0);
		if (m_Renderer)
		{
			SDL_SetRenderDrawColor(m_Renderer, 10, 0, 255, SDL_ALPHA_OPAQUE);
			std::cout << "Renderer Created!..." << std::endl;
			std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;

			// Y-Achse invertieren
			SDL_RenderSetScale(m_Renderer, 1, -1);
			SDL_RenderSetViewport(m_Renderer, NULL);

		}
		m_IsRunning = true;
	}
	else
	{
		m_IsRunning = false; // stop loop when Initialisation failed
	}


	std::cout << "Press A to Activate AttackMode" << std::endl;
	std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
	std::cout << "Press W to Activate MoveMode" << std::endl;
	std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
	std::cout << "Press D to Activate DefenseMode" << std::endl;
	std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
	std::cout << "Click with Left Mouse Button into the marked squares to perform an action" << std::endl;
	std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
	std::cout << "Press Backspace to undo actions!" << std::endl;
	std::cout << "But be aware! Buffs do not transition well into the past!.." << std::endl;
	std::cout << "Good Luck!..." << std::endl;
	std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
	


}


float GameManager::WaitForNextFrameAndReturnDeltaTime(int& prevTick)
{
	int currentTick = SDL_GetTicks();
	int delta = currentTick - prevTick;

	if (delta < TICK_INTERVAL)
	{
		int waitTime = TICK_INTERVAL - delta;
		SDL_Delay(waitTime);
	}

	int deltaAfterWait = SDL_GetTicks() - prevTick;
	prevTick = currentTick; // Aktualisierung von prevTick nach der Berechnung der Delta-Zeit

	float TimeDelta = 0.001f * (float)deltaAfterWait;
	return TimeDelta;
}


void GameManager::AddEntityToGame(Entity* _entity)
{
	m_Entities.push_back(_entity);
}

void GameManager::AddEnemy(Enemy1* _enemy)
{
	m_Enemies.push_back(_enemy);
}


void GameManager::HandleSDLEvent()
{
	SDL_Event event;
	SDL_PollEvent(&event);

	int mouseX, mouseY;
	SDL_GetMouseState(&mouseX, &mouseY);

	int cellXMouse = mouseX / CELL_SIZE;
	int cellYMouse = mouseY / CELL_SIZE;

	Player* player = nullptr;
	int cellXPlayer = 0, cellYPlayer = 0;

	for (Entity* entity : m_Entities) {
		player = dynamic_cast<Player*>(entity);
		if (player != nullptr) {
			// Spieler gefunden, berechne die Zellenkoordinaten des Spielers
			cellXPlayer = player->GetXPos() / CELL_SIZE;
			cellYPlayer = player->GetYPos() / CELL_SIZE * -1; // y Achse invertiert
			break;
		}
	}

	if (player != nullptr) {
		// Spieler gefunden, Highlight-Logik ausführen
		for (Entity* entity : m_Entities) {
			Grid* gridEntity = dynamic_cast<Grid*>(entity);
			if (gridEntity != nullptr) {
				// Grid-Komponente gefunden, Highlight-Zellen berechnen und markieren
				gridEntity->HighlightCell(cellXMouse, cellYMouse, cellXPlayer, cellYPlayer, *player);
			}
		}
	}
	else {
		std::cout << "Player not found!" << std::endl;
	}


	switch (event.type)
	{
	case SDL_QUIT:
		m_IsRunning = false;
		break;
	case SDL_KEYDOWN:
		switch (event.key.keysym.sym) {
		case SDLK_BACKSPACE:
			for (Entity* entity : m_Entities)
			{
				Character* character = dynamic_cast<Character*>(entity);
				if (character != nullptr)
				{
					if(!character->GetIsDead())
					character->UndoLastCommand();
				}
			}
			break;
		}
	default:
		break;
	}


	for (Entity* entity : m_Entities) {

		if (entity->HasComponent<PlayerInputControllerComponent>())
		{
			entity->GetComp<PlayerInputControllerComponent>()->HandleInput(event, m_Enemies);
		}
	}

	
}

void GameManager::Update(float _TimeDelta)
{
	for (Entity* entity : m_Entities) {
		entity->Update(_TimeDelta);
	}
}

void GameManager::Render()
{
	SDL_SetRenderDrawColor(m_Renderer, 10, 0, 20, SDL_ALPHA_OPAQUE);
	SDL_RenderClear(m_Renderer);

	for (Entity* entity : m_Entities) {
		entity->Render(m_Renderer);
	}
	SDL_RenderPresent(m_Renderer);

}


void GameManager::CleanUp()
{

	for (Entity* entity : m_Entities)
	{
		delete entity;
	}

	m_Enemies.clear(); // enemies nur vector clearen da sie von Entity schon gelöscht werden.
	m_Entities.clear(); 
	std::cout << "Entities Cleared!..." << std::endl;

	// SDL-Fenster und Renderer zerstören
	SDL_DestroyRenderer(m_Renderer);
	std::cout << "Renderer Destroyed!..." << std::endl;
	SDL_DestroyWindow(m_Window);
	std::cout << "Window Destroyed!..." << std::endl;

	SDL_Quit();

	std::cout << "Game Cleaned!..." << std::endl;
}


bool GameManager::Running() const
{
	return m_IsRunning;
}


