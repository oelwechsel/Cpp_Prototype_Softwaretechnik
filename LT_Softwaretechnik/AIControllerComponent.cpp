#include "AIControllerComponent.h"


void AIControllerComponent::Update(float _TimeDelta)
{

}

void AIControllerComponent::HandleBehaviour(Player& player)
{
	
	int playerCellX = player.GetXPos() / CELL_SIZE;
	int playerCellY = player.GetYPos() / CELL_SIZE * -1;
	int enemyCellX = m_Entity->GetXPos() / CELL_SIZE;
	int enemyCellY = m_Entity->GetYPos() / CELL_SIZE * -1;

	// Links
	bool isAdjacentLeft = (playerCellX == enemyCellX - 1 && playerCellY == enemyCellY);

	// Rechts
	bool isAdjacentRight = (playerCellX == enemyCellX + 1 && playerCellY == enemyCellY);

	// Unten
	bool isAdjacentBottom = (playerCellX == enemyCellX && playerCellY == enemyCellY + 1);

	// Oben
	bool isAdjacentTop = (playerCellX == enemyCellX && playerCellY == enemyCellY - 1);

	// Oben links
	bool isAdjacentTopLeft = (playerCellX == enemyCellX - 1 && playerCellY == enemyCellY - 1);

	// Oben rechts
	bool isAdjacentTopRight = (playerCellX == enemyCellX + 1 && playerCellY == enemyCellY - 1);

	// Unten links
	bool isAdjacentBottomLeft = (playerCellX == enemyCellX - 1 && playerCellY == enemyCellY + 1);

	// Unten rechts
	bool isAdjacentBottomRight = (playerCellX == enemyCellX + 1 && playerCellY == enemyCellY + 1);

	// is Player Near Check
	bool isPlayerNear = isAdjacentLeft || isAdjacentRight || isAdjacentBottom || isAdjacentTop || isAdjacentTopLeft || isAdjacentTopRight || isAdjacentBottomLeft || isAdjacentBottomRight;



	Enemy1* enemy = GetEnemy();

	if (!enemy->GetIsDead()) 
	{
		int random = rand() % 3;
		if (isPlayerNear) // Gegner greift häufiger an wenn spieler in der Nähe ist.
		{
			random = rand() % 6;
		}


		if (random == 0)
		{
			int randomm = rand() % 4;
			switch (randomm)
			{
			case 0:
				if (!isAdjacentRight)
				{
					enemy->AddAndExecuteCommand(new MoveCommand(enemy, MoveSpeed, 0));
				}
				break;
			case 1:
				if (!isAdjacentLeft)
				{
					enemy->AddAndExecuteCommand(new MoveCommand(enemy, -MoveSpeed, 0));
				}
				break;
			case 2:
				if (!isAdjacentTop)
				{
					enemy->AddAndExecuteCommand(new MoveCommand(enemy, 0, MoveSpeed));
				}
				break;
			case 3:
				if (!isAdjacentBottom)
				{
					enemy->AddAndExecuteCommand(new MoveCommand(enemy, 0, -MoveSpeed));
				}
				break;
			}

		}
		else
		{
			if (isAdjacentTopLeft)
			{
				if (player.m_Mode == PlayerMode::E_DefenseMode)
				{
					std::cout << "Player : " << player.GetEntityName() << " defends himself from and takes half the damage " << "(" << enemy->GetDamageOutput() / 2 << ")" << " but buffs his next Attack!...: " << std::endl;
					std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
					player.AddAndExecuteCommand(new DefendCommand(&player, enemy->GetDamageOutput()));
				}
				else
				{
					std::cout << "Enemy: " << enemy->GetEntityName() << " attacked Player: " << player.GetEntityName() << " for " << enemy->GetDamageOutput() << " Damage!..." << std::endl;
					std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
					enemy->AddAndExecuteCommand(new AttackCommand(&player, enemy->GetDamageOutput()));
				}
			}
			else if (isAdjacentTopRight)
			{
				if (player.m_Mode == PlayerMode::E_DefenseMode)
				{
					std::cout << "Player : " << player.GetEntityName() << " defends himself from and takes half the damage " << "(" << enemy->GetDamageOutput() / 2 << ")" << " but buffs his next Attack!...: " << std::endl;
					std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
					player.AddAndExecuteCommand(new DefendCommand(&player, enemy->GetDamageOutput()));
				}
				else
				{
					std::cout << "Enemy: " << enemy->GetEntityName() << " attacked Player: " << player.GetEntityName() << " for " << enemy->GetDamageOutput() << " Damage!..." << std::endl;
					std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
					enemy->AddAndExecuteCommand(new AttackCommand(&player, enemy->GetDamageOutput()));
				}
			}
			else if (isAdjacentBottomLeft)
			{
				if (player.m_Mode == PlayerMode::E_DefenseMode)
				{
					std::cout << "Player : " << player.GetEntityName() << " defends himself from and takes half the damage " << "(" << enemy->GetDamageOutput() / 2 << ")" << " but buffs his next Attack!...: " << std::endl;
					std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
					player.AddAndExecuteCommand(new DefendCommand(&player, enemy->GetDamageOutput()));
				}
				else
				{
					std::cout << "Enemy: " << enemy->GetEntityName() << " attacked Player: " << player.GetEntityName() << " for " << enemy->GetDamageOutput() << " Damage!..." << std::endl;
					std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
					enemy->AddAndExecuteCommand(new AttackCommand(&player, enemy->GetDamageOutput()));
				}
			}
			else if (isAdjacentBottomRight)
			{
				if (player.m_Mode == PlayerMode::E_DefenseMode)
				{
					std::cout << "Player : " << player.GetEntityName() << " defends himself from and takes half the damage " << "(" << enemy->GetDamageOutput() / 2 << ")" << " but buffs his next Attack!...: " << std::endl;
					std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
					player.AddAndExecuteCommand(new DefendCommand(&player, enemy->GetDamageOutput()));
				}
				else
				{
					std::cout << "Enemy: " << enemy->GetEntityName() << " attacked Player: " << player.GetEntityName() << " for " << enemy->GetDamageOutput() << " Damage!..." << std::endl;
					std::cout << "---------------------------------------------------------------------------------------------------------------------------" << std::endl;
					enemy->AddAndExecuteCommand(new AttackCommand(&player, enemy->GetDamageOutput()));
				}
			}
			else
			{
				// Do nothing and wait
				enemy->AddAndExecuteCommand(new StandStillCommand());
			}
		}
	}
	
}

 inline Enemy1* AIControllerComponent::GetEnemy()
{
	Character* character = dynamic_cast<Character*>(m_Entity);
	if (character != nullptr) 
	{
		Enemy1* enemy = dynamic_cast<Enemy1*>(character);
		if (enemy != nullptr) 
		{
			return enemy;
		}
	}
	return nullptr;
}
