#include "GameManager.hpp"
#include "TowerManager.hpp"
#include "EnemyManager.hpp"
#include <SDL3/SDL_log.h>

namespace gep::towerdefence
{

	auto GameManager::Start() noexcept -> void
	{
		towerPlacements =
		{
			glm::vec3(-3.5f,  3.0f, 0.0f),
			glm::vec3(-1.5f,  3.0f, 0.0f),
			glm::vec3(-1.5f, -1.0f, 0.0f),
		};

		occupiedPlacements =
		{
			nullptr,
			nullptr,
			nullptr,
		};

		GameOver();
	}

	auto GameManager::Update(float deltaTime) noexcept -> void
	{

	}

	auto GameManager::UpdateMoney(float delta) noexcept -> void 
	{
		money += static_cast<int>(delta);
	}

	auto GameManager::UpdateHealth(float delta) noexcept -> void
	{
		health += static_cast<int>(delta);
		SDL_Log("Health left %i", health);
		if (health <= 0)
			GameOver();
	}

	auto GameManager::NumberPressed(int chosenNum) noexcept -> void
	{
		if (gameOver)
			return;


		chosenNum--;

		if (isUpgrading)
		{
			ChooseUpgradeSlot(chosenNum);
		}
		else if(!isPlacing)
		{
			auto type = static_cast<TowerType>(chosenNum);
			ChooseTowerToBuild(type);
			isPlacing = true;
		}
		else if (isPlacing) 
		{
			glm::vec3 placingPos = glm::vec3{ -1.0f };

			if (!occupiedPlacements[chosenNum])
			{
				placingPos = towerPlacements[chosenNum];
				currentSlot = chosenNum;

			}
			else
				return;
			
			currentTower->get_game_object()->get_transform().set_position(placingPos);
			currentTower->GetTower()->get_game_object()->get_transform().set_position(placingPos);
		}
	}


	auto GameManager::ChooseTowerToBuild(TowerType towerType) noexcept -> void
	{

		currentPrice = TowerManager::instance().GetTowerPrice(towerType);

		if (currentTower != nullptr || money < currentPrice)
			return;

		int freeSlot = FirstAvailableSlot();

		if (freeSlot == -1)
			return;

		currentSlot = freeSlot;

		glm::vec3 placingPos = towerPlacements[freeSlot];

		currentTower = TowerManager::instance().SpawnTower(placingPos, towerType);
		TowerManager::instance().ShowRanges(true);
	}

	auto GameManager::ChooseUpgradeSlot(int chosenSlot) noexcept -> void
	{

		if (occupiedPlacements[chosenSlot] == nullptr)
			return;

		if (currentTower != nullptr)
			currentTower->ShowRange(false);


		currentTower = occupiedPlacements[chosenSlot];

		currentTower->ShowRange(true);
	}

	auto GameManager::ConfirmAction() noexcept -> void
	{
		if (currentTower == nullptr)
			return;

		if (isPlacing) 
		{
			money -= currentPrice;
			currentTower->ActivateRange();
			occupiedPlacements[currentSlot] = currentTower;
			TowerManager::instance().ShowRanges(false);
			currentTower = nullptr;
			isPlacing = false;
			isUpgrading = false;
		}
		else 
		{
			int upgradePrice = currentTower->GetTower()->GetUpgradePrice();

			if (money > upgradePrice && currentTower->UpgradeTower())
				money -= upgradePrice;
			
		}

		SDL_Log("Money left %i ", money);
	

	}

	auto GameManager::BeginUpgrade() noexcept -> void
	{
		if (!isPlacing)
			isUpgrading = true;
		else
			return;

		int occupiedSlot = FirstOccupiedSlot();

		if (occupiedSlot == -1)
			return;

		currentSlot = occupiedSlot;

		ChooseUpgradeSlot(currentSlot);
	}

	auto GameManager::CancelAction() noexcept -> void
	{
		if (currentTower == nullptr)
			return;

		if(isPlacing)
		  TowerManager::instance().RemoveTower(currentTower);

		TowerManager::instance().ShowRanges(false);

		currentTower = nullptr;

		isPlacing = false;
		isUpgrading = false;

	}

	auto GameManager::FirstAvailableSlot() noexcept -> int 
	{
		for (int i = 0; i < towerPlacements.size(); i++)
		{
			if (occupiedPlacements[i] == nullptr)
			{
				return i;
			}
			else if (i == towerPlacements.size() - 1)
				return -1;
		}
	}

	auto GameManager::FirstOccupiedSlot() noexcept -> int
	{
		for (int i = 0; i < towerPlacements.size(); i++)
		{
			if (occupiedPlacements[i] != nullptr)
			{
				return i;
			}
			else if (i == towerPlacements.size() - 1)
				return -1;
		}
	}
	auto GameManager::GameOver() noexcept -> void
	{
		SDL_Log("Game Over, Press Space to Continue");
		gameOver = true;
		CancelAction();
		
		for (int i = 0; i < towerPlacements.size(); i++)
		{
			if (occupiedPlacements[i] != nullptr)
			{
				occupiedPlacements[i]->GameOver();
			}
		}

		EnemyManager::instance().GameOver();

		occupiedPlacements =
		{
			nullptr,
			nullptr,
			nullptr,
		};
	}

	auto GameManager::WaveOver() noexcept -> void
	{
		SDL_Log("Wave Over, Press Space to Continue");
		waveOver = true;
	}

	auto GameManager::ContinueGame() noexcept -> void
	{
		if(waveOver)
		{
			SDL_Log("Continue Wave");
			EnemyManager::instance().StartNextWave();
			waveOver = false;
		}

		if(gameOver)
		{
			SDL_Log("Restarting Game");
			gameOver = false;
			EnemyManager::instance().StartNewGame();
			TowerManager::instance().StartNewGame();

			money = 1000;
			health = 100;
		}
	}

}