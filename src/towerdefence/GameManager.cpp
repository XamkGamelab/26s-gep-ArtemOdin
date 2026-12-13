#include "GameManager.hpp"
#include "TowerManager.hpp"
#include "EnemyManager.hpp"
#include <SDL3/SDL_log.h>
#include "core/UIManager.hpp"
#include "core/game_object.hpp"
#include "core/Scene.hpp"
#include "core/ResourceManager.hpp"
#include "components/SpriteRenderer.hpp"
#include <vector>

namespace gep::towerdefence
{
	using UIManager = core::UIManager;
	using UIElement = core::UIElement;

	auto GameManager::Start() noexcept -> void
	{
		towerPlacements =
		{
			glm::vec3(-7.4f, -1.4f, 0.0f), 
			glm::vec3(-4.4f, 0.0f, 0.0f),
			glm::vec3(-4.4f, -1.4f, 0.0f), 
			glm::vec3(-1.2f, -1.4f, 0.0f), 
			glm::vec3(-1.2f,  0.0f, 0.0f), 
			glm::vec3(2.2f,  0.2f, 0.0f),
			glm::vec3(2.2f, -1.4f, 0.0f), 
			glm::vec3(5.5f, -1.4f, 0.0f),
			glm::vec3(5.5f,  1.4f, 0.0f), 
			glm::vec3(7.7f,  1.4f, 0.0f),
		};

		for (int i = 0; i < towerPlacements.size(); i++)
		{
			occupiedPlacements.push_back(nullptr);
			UIElement* TowerSlot = UIManager::instance().CreateUIElement("TowerSlot", towerPlacements[i]);
			TowerSlot->CreateImage(nullptr, glm::vec4{ 1.0f, 1.0f, 1.0f, 1.0f }, glm::vec3{ 0.0f }, glm::vec3{ 1.0f }, glm::vec3{ 1.0f });
			TowerSlot->CreateText((std::to_string(i+1)).c_str(), SDL_Color(0, 0, 0, 255), glm::vec3{0.0f}, 1.0f);
			TowerSlot->SetActive(false);
			placementElements.push_back(TowerSlot);
		}


		UIElement* GameOverText = UIManager::instance().CreateUIElement("GameOverWindow", glm::vec3{ 0.0f, 3.0f, 0.0f });

		GameOverText->CreateText(" ", SDL_Color{ 255,255,255,255 }, glm::vec3{ 0.0f }, 0.5f);



		UIElement* HealthText = UIManager::instance().CreateUIElement("HealthWindow", glm::vec3{ 0.0f, 4.5f, 0.0f });

		HealthText->CreateText("HEALTH: 0", SDL_Color{ 255,0,0,255 }, glm::vec3{ 0.0f }, 0.5f);


		UIElement* MoneyText = UIManager::instance().CreateUIElement("MoneyWindow", glm::vec3{ 0.0f, 4.0f, 0.0f });

		MoneyText->CreateText("MONEY: 0", SDL_Color{ 0,255,0,255 }, glm::vec3{ 0.0f }, 0.5f);


		GameOver("PRESS SPACE TO START THE GAME");

	}

	auto GameManager::Update(float deltaTime) noexcept -> void
	{

	}

	auto GameManager::UpdateMoney(float delta) noexcept -> void 
	{
		money += static_cast<int>(delta);

		UIManager::instance().GetUIElement("MoneyWindow")->ChangeText(("MONEY: " + std::to_string(money)).c_str());

		TowerManager::instance().UpdateMenu(money);
	}

	auto GameManager::UpdateHealth(float delta) noexcept -> void
	{
		health += static_cast<int>(delta);

		if (health <= 0)
			health = 0;

		UIManager::instance().GetUIElement("HealthWindow")->ChangeText(("HEALTH: " + std::to_string(health)).c_str());

		if (health <= 0)
			GameOver("YOU LOST! PRESS SPACE TO CONTINUE");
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
			if (chosenNum >= 3)
				return;

			auto type = static_cast<TowerType>(chosenNum);
			ChooseTowerToBuild(type);
		}
		else if (isPlacing) 
		{
			glm::vec3 placingPos = glm::vec3{ -1.0f };

			if (!occupiedPlacements[chosenNum])
			{
				placementElements[chosenNum]->SetInteractable(true);
				placementElements[currentSlot]->SetInteractable(false);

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

		for (int i = 0; i < occupiedPlacements.size(); i++)
		{
			if(occupiedPlacements[i] == nullptr)
			{
				placementElements[i]->SetActive(true);
				placementElements[i]->SetInteractable(false);
			}
		}

		placementElements[currentSlot]->SetInteractable(true);

		isPlacing = true;
	}

	auto GameManager::ChooseUpgradeSlot(int chosenSlot) noexcept -> void
	{

		if (occupiedPlacements[chosenSlot] == nullptr)
			return;

		if (currentTower != nullptr)
		{
			currentTower->ShowRange(false);
			currentTower->GetUpgradeElement()->SetInteractable(false);
		}

		currentTower = occupiedPlacements[chosenSlot];

		currentTower->ShowRange(true);

		currentTower->GetUpgradeElement()->SetInteractable(true);
	}

	auto GameManager::ConfirmAction() noexcept -> void
	{
		if (currentTower == nullptr)
			return;

		if (isPlacing) 
		{
			UpdateMoney(-currentPrice);
			currentTower->ActivateRange();
			currentTower->GetTower()->SetUpgradeElement();
			occupiedPlacements[currentSlot] = currentTower;
			TowerManager::instance().ShowRanges(false);
			currentTower = nullptr;
			isPlacing = false;
			isUpgrading = false;

			for(UIElement* placementElement : placementElements)
			{
				placementElement->SetActive(false);
			}
		}
		else 
		{
			int upgradePrice = currentTower->GetTower()->GetUpgradePrice();

			if (money > upgradePrice && currentTower->UpgradeTower())
				UpdateMoney(-upgradePrice);
			
		}	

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

		for (int i = 0; i < occupiedPlacements.size(); i++)
		{
			if (occupiedPlacements[i] != nullptr)
			{
				occupiedPlacements[i]->GetUpgradeElement()->SetActive(true);
				occupiedPlacements[i]->GetUpgradeElement()->SetInteractable(false);
			}
		}

		ChooseUpgradeSlot(currentSlot);
	}

	auto GameManager::CancelAction() noexcept -> void
	{
		if (currentTower == nullptr)
			return;

		if(isPlacing)
		{
			TowerManager::instance().RemoveTower(currentTower);
			TowerManager::instance().UpdateMenu(money);
		}

		TowerManager::instance().ShowRanges(false);

		currentTower = nullptr;

		isPlacing = false;
		isUpgrading = false;

		for (UIElement* placementElement : placementElements)
		{
			placementElement->SetInteractable(false);
			placementElement->SetActive(false);
		}

		for (int i = 0; i < occupiedPlacements.size(); i++)
		{
			if (occupiedPlacements[i] != nullptr)
			{
				occupiedPlacements[i]->GetUpgradeElement()->SetInteractable(false);
				occupiedPlacements[i]->GetUpgradeElement()->SetActive(false);
			}
		}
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
	auto GameManager::GameOver(const char* text) noexcept -> void
	{

		UIManager::instance().GetUIElement("GameOverWindow")->ChangeText(text);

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

		for (int i = 0; i < towerPlacements.size(); i++)
		{
			occupiedPlacements[i] = 0;
			placementElements[i]->SetActive(false);
		}
	}

	auto GameManager::WaveOver() noexcept -> void
	{
		UIManager::instance().GetUIElement("GameOverWindow")->ChangeText("WAVE OVER! PRESS SPACE TO CONTINUE");
		UpdateMoney(50);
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
			waveOver = false;
			EnemyManager::instance().StartNewGame();
			TowerManager::instance().StartNewGame();

			money = 300;
			health = 200;

			UpdateMoney(0);
			UpdateHealth(0);
		}

		UIManager::instance().GetUIElement("GameOverWindow")->ChangeText(" ");

	}

}