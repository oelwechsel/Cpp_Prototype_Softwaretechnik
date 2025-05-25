#include "PlayerInputControllerComponent.h"

void PlayerInputControllerComponent::Update(float _TimeDelta)
{

}

void PlayerInputControllerComponent::HandleInput(const SDL_Event event, const std::vector<Enemy1*>& _Enemies)
{

	Player* player = GetPlayer();

	int mouseX, mouseY;
	SDL_GetMouseState(&mouseX, &mouseY);

	// Überprüfen, ob die Mausposition eine benachbarte Zelle des Spielers ist
	int cellXMouse = mouseX / CELL_SIZE;
	int cellYMouse = mouseY / CELL_SIZE;
	int cellXPlayer = m_Entity->GetXPos() / CELL_SIZE;
	int cellYPlayer = m_Entity->GetYPos() / CELL_SIZE * -1;

	// Links
	bool isAdjacentLeft = (cellXMouse == cellXPlayer - 1 && cellYMouse == cellYPlayer);

	// Rechts
	bool isAdjacentRight = (cellXMouse == cellXPlayer + 1 && cellYMouse == cellYPlayer);

	// Unten
	bool isAdjacentBottom = (cellXMouse == cellXPlayer && cellYMouse == cellYPlayer + 1);

	// Oben
	bool isAdjacentTop = (cellXMouse == cellXPlayer && cellYMouse == cellYPlayer - 1);

	// Oben links
	bool isAdjacentTopLeft = (cellXMouse == cellXPlayer - 1 && cellYMouse == cellYPlayer - 1);

	// Oben rechts
	bool isAdjacentTopRight = (cellXMouse == cellXPlayer + 1 && cellYMouse == cellYPlayer - 1);

	// Unten links
	bool isAdjacentBottomLeft = (cellXMouse == cellXPlayer - 1 && cellYMouse == cellYPlayer + 1);

	// Unten rechts
	bool isAdjacentBottomRight = (cellXMouse == cellXPlayer + 1 && cellYMouse == cellYPlayer + 1);


	// Wenn die Mausposition und die Spielerposition übereinstimmen
	bool isAdjacentCenter = (cellXMouse == cellXPlayer && cellYMouse == cellYPlayer);

	bool isEnemyOnLeft = false;
	bool isEnemyOnRight = false;
	bool isEnemyAbove = false;
	bool isEnemyBelow = false;
	bool isEnemyDiagonalTopLeft = false;
	bool isEnemyDiagonalTopRight = false;
	bool isEnemyDiagonalBottomLeft = false;
	bool isEnemyDiagonalBottomRight = false;

	for (Enemy1* enemy : _Enemies) {
		// Holen Sie die Zellenposition des Gegners
		int enemyCellX = enemy->GetXPos() / CELL_SIZE;
		int enemyCellY = enemy->GetYPos() / CELL_SIZE * -1;

		// Überprüfen, ob der Gegner sich links vom Spieler befindet
		if (enemyCellX == cellXPlayer - 1 && enemyCellY == cellYPlayer) {
			isEnemyOnLeft = true;
		}

		// Überprüfen, ob der Gegner sich rechts vom Spieler befindet
		if (enemyCellX == cellXPlayer + 1 && enemyCellY == cellYPlayer) {
			isEnemyOnRight = true;
		}

		// Überprüfen, ob der Gegner sich über dem Spieler befindet
		if (enemyCellY == cellYPlayer - 1 && enemyCellX == cellXPlayer) {
			isEnemyAbove = true;
		}

		// Überprüfen, ob der Gegner sich unter dem Spieler befindet
		if (enemyCellY == cellYPlayer + 1 && enemyCellX == cellXPlayer) {
			isEnemyBelow = true;
		}

		// Überprüfen, ob der Gegner sich diagonal links oben vom Spieler befindet
		if (enemyCellX == cellXPlayer - 1 && enemyCellY == cellYPlayer - 1) {
			isEnemyDiagonalTopLeft = true;
		}

		// Überprüfen, ob der Gegner sich diagonal rechts oben vom Spieler befindet
		if (enemyCellX == cellXPlayer + 1 && enemyCellY == cellYPlayer - 1) {
			isEnemyDiagonalTopRight = true;
		}

		// Überprüfen, ob der Gegner sich diagonal links unten vom Spieler befindet
		if (enemyCellX == cellXPlayer - 1 && enemyCellY == cellYPlayer + 1) {
			isEnemyDiagonalBottomLeft = true;
		}

		// Überprüfen, ob der Gegner sich diagonal rechts unten vom Spieler befindet
		if (enemyCellX == cellXPlayer + 1 && enemyCellY == cellYPlayer + 1) {
			isEnemyDiagonalBottomRight = true;
		}
	}
	bool isEnemyNear = isEnemyOnLeft || isEnemyOnRight || isEnemyAbove || isEnemyBelow ||
		isEnemyDiagonalTopLeft || isEnemyDiagonalTopRight ||
		isEnemyDiagonalBottomLeft || isEnemyDiagonalBottomRight;

	bool isEnemyNearVerticalAndHorizontal = isEnemyOnLeft || isEnemyOnRight || isEnemyAbove || isEnemyBelow;



	switch (event.type) {

	case SDL_MOUSEBUTTONDOWN:

		if (event.button.button == SDL_BUTTON_LEFT)
		{
			if (player->m_Mode == PlayerMode::E_MoveMode && player->HasComponent<MoveComponent>() == true)
			{
				if (!player->GetIsDead())
				{
					// HIER ENEMY AKTION ZUERST DAMIT SPIELER NICHT IN ATTACK BEREICH MOVED UND ATTACKED WIRD!!
					if (isAdjacentTop && !isEnemyAbove)
					{
						for (Enemy1* enemy : _Enemies)
						{
							if (!enemy->GetIsDead())
							{
								enemy->GetComp<AIControllerComponent>()->HandleBehaviour(*player);
							}
						}
						player->AddAndExecuteCommand(new MoveCommand(m_Entity, 0, MoveSpeed));

					}
					else if (isAdjacentLeft && !isEnemyOnLeft)
					{

						for (Enemy1* enemy : _Enemies)
						{
							if (!enemy->GetIsDead())
							{
								enemy->GetComp<AIControllerComponent>()->HandleBehaviour(*player);
							}
						}
						player->AddAndExecuteCommand(new MoveCommand(m_Entity, -MoveSpeed, 0));
					}
					else if (isAdjacentBottom && !isEnemyBelow)
					{

						for (Enemy1* enemy : _Enemies)
						{
							if (!enemy->GetIsDead())
							{
								enemy->GetComp<AIControllerComponent>()->HandleBehaviour(*player);
							}
						}
						player->AddAndExecuteCommand(new MoveCommand(m_Entity, 0, -MoveSpeed));
					}
					else if (isAdjacentRight && !isEnemyOnRight)
					{

						for (Enemy1* enemy : _Enemies)
						{
							if (!enemy->GetIsDead())
							{
								enemy->GetComp<AIControllerComponent>()->HandleBehaviour(*player);
							}
						}
						player->AddAndExecuteCommand(new MoveCommand(m_Entity, MoveSpeed, 0));
					}
					else
					{
						std::cout << "Please press a marked square!..." << std::endl;
						std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
					}

				}
			}
			else if (player->m_Mode == PlayerMode::E_AttackMode && player->HasComponent<AttackComponent>() == true)
			{
				if (!player->GetIsDead())
				{
					// Überprüfen, ob ein Feind in der Nähe ist und in welche Richtung er sich befindet
					for (Enemy1* enemy : _Enemies) {
						int enemyCellX = enemy->GetXPos() / CELL_SIZE;
						int enemyCellY = enemy->GetYPos() / CELL_SIZE * -1;

						if (!enemy->GetIsDead())
						{
							if (isAdjacentTopLeft)
							{
								if (enemyCellX == cellXPlayer - 1 && enemyCellY == cellYPlayer - 1)
								{
									std::cout << "Player: " << player->GetEntityName() << " attacked Enemy: " << enemy->GetEntityName() << " for " << player->GetDamageOutput() << " Damage!..." << std::endl;
									std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
									enemy->GetComp<AIControllerComponent>()->HandleBehaviour(*player);
									player->AddAndExecuteCommand(new AttackCommand(enemy, player->GetDamageOutput()));
									player->SetDamageOutput(20);
								}
								else
								{
									std::cout << "Character: " << enemy->GetEntityName() << " Not In Range To Attack" << std::endl;
									std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;

								}
							}
							else if (isAdjacentTopRight)
							{
								if (enemyCellX == cellXPlayer + 1 && enemyCellY == cellYPlayer - 1)
								{
									std::cout << "Player: " << player->GetEntityName() << " attacked Enemy: " << enemy->GetEntityName() << " for " << player->GetDamageOutput() << " Damage!..." << std::endl;
									std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
									enemy->GetComp<AIControllerComponent>()->HandleBehaviour(*player);
									player->AddAndExecuteCommand(new AttackCommand(enemy, player->GetDamageOutput()));
									player->SetDamageOutput(20);
								}
								else
								{

									std::cout << "Character: " << enemy->GetEntityName() << " Not In Range To Attack" << std::endl;
									std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;

								}
							}
							else if (isAdjacentBottomLeft)
							{
								if (enemyCellX == cellXPlayer - 1 && enemyCellY == cellYPlayer + 1)
								{
									std::cout << "Player: " << player->GetEntityName() << " attacked Enemy: " << enemy->GetEntityName() << " for " << player->GetDamageOutput() << " Damage!..." << std::endl;
									std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
									enemy->GetComp<AIControllerComponent>()->HandleBehaviour(*player);
									player->AddAndExecuteCommand(new AttackCommand(enemy, player->GetDamageOutput()));
									player->SetDamageOutput(20);
								}
								else
								{

									std::cout << "Character: " << enemy->GetEntityName() << " Not In Range To Attack" << std::endl;
									std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;

								}
							}
							else if (isAdjacentBottomRight)
							{
								if (enemyCellX == cellXPlayer + 1 && enemyCellY == cellYPlayer + 1)
								{
									std::cout << "Player: " << player->GetEntityName() << " attacked Enemy: " << enemy->GetEntityName() << " for " << player->GetDamageOutput() << " Damage!..." << std::endl;
									std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
									enemy->GetComp<AIControllerComponent>()->HandleBehaviour(*player);
									player->AddAndExecuteCommand(new AttackCommand(enemy, player->GetDamageOutput()));
									player->SetDamageOutput(20);
								}
								else
								{

									std::cout << "Character: " << enemy->GetEntityName() << " Not In Range To Attack" << std::endl;
									std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;

								}
							}
							else
							{
								std::cout << "Please press a marked square!..." << std::endl;
								std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
							}
						}
					}
				}

			}
			else if (player->m_Mode == PlayerMode::E_DefenseMode && player->HasComponent<DefendComponent>() == true)
			{
				if (!player->GetIsDead())
				{
					if (isAdjacentCenter)
					{
						if (isEnemyNear)
						{
							for (Enemy1* enemy : _Enemies)
							{
								if (isEnemyNearVerticalAndHorizontal)
								{
									std::cout << "Character: " << player->GetEntityName() << " tries To defend himself, but there is no Enemy attacking!..." << std::endl;
									std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
								}
								else
								{
									enemy->GetComp<AIControllerComponent>()->HandleBehaviour(*player);
								}
							}
						}
						else
						{
							std::cout << "Character: " << player->GetEntityName() << " tries To defend himself, but there is no Enemy attacking!..." << std::endl;
							std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
						}
					}
					else
					{
						std::cout << "Please press a marked square!..." << std::endl;
						std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
					}
				}

			}
		}
		break;
		// Switch Player Mode
	case SDL_KEYDOWN:
		switch (event.key.keysym.sym) {
		case SDLK_a: // Attack
			player->m_Mode = PlayerMode::E_AttackMode;
			break;
		case SDLK_w: // walk
			player->m_Mode = PlayerMode::E_MoveMode;
			break;
		case SDLK_d: // defense
			player->m_Mode = PlayerMode::E_DefenseMode;
			break;

		default:
			break;
		}
	default:
		break;
	}
}

inline Player* PlayerInputControllerComponent::GetPlayer()
{
	Character* character = dynamic_cast<Character*>(m_Entity);
	if (character != nullptr)
	{
		Player* player = dynamic_cast<Player*>(character);
		if (player != nullptr)
		{
			return player;
		}
	}
	return nullptr;
}