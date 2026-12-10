#include "GameManager.hpp"
#include "TowerManager.hpp"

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
	}

	auto GameManager::Update(float deltaTime) noexcept -> void
	{

	}

	auto GameManager::UpdateMoney(float delta) noexcept -> void 
	{
		money += delta;
	}

	auto GameManager::ChooseTower(TowerType towerType) noexcept -> void
	{
		if (currentTower != nullptr)
			return;

		glm::vec3 initialPos = towerPlacements[0];
		currentTower = TowerManager::instance().SpawnTower(initialPos, towerType);
		TowerManager::instance().ShowRanges(true);
	}

	auto GameManager::ChoosePosition(int chosenNum) noexcept -> void
	{
		if (currentTower == nullptr)
			return;

		glm::vec3 chosenPos = towerPlacements[chosenNum - 1];

		currentTower->get_game_object()->get_transform().set_position(chosenPos);
		currentTower->GetTower()->get_game_object()->get_transform().set_position(chosenPos);
	}

	auto GameManager::ConfirmTower() noexcept -> void
	{
		if (currentTower == nullptr)
			return;

		currentTower->ActivateRange();
		TowerManager::instance().ShowRanges(false);

		currentTower = nullptr;

	}

	auto GameManager::CancelTower() noexcept -> void
	{
		if (currentTower == nullptr)
			return;

		TowerManager::instance().RemoveTower(currentTower);

		currentTower = nullptr;

	}
}