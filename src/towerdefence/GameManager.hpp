#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "components/TowerRange.hpp"
#include "TowerTypes.hpp"

namespace gep::towerdefence
{

	using TowerRange = core::component::TowerRange;
	using TowerType = towertypes::TowerType;

	class [[nodiscard]] GameManager
	{

	public:
		static auto instance() -> GameManager&
		{
			static GameManager static_instance;
			return static_instance;
		}

		GameManager(const GameManager&) = delete;
		GameManager(GameManager&&) = delete;
		GameManager operator=(const GameManager&) = delete;
		GameManager operator=(GameManager&&) = delete;

		auto Update(float deltaTime) noexcept -> void;

		auto UpdateMoney(float delta) noexcept -> void;

		auto ChooseTower(TowerType towerType) noexcept -> void;

		auto ConfirmTower() noexcept -> void;

		auto ChoosePosition(int chosenNum) noexcept -> void;

		auto CancelTower() noexcept -> void;

	private:
		GameManager()
		{
			Start();
		};

		~GameManager() = default;

		auto Start() noexcept -> void;

		std::vector<glm::vec3> towerPlacements;

		TowerRange* currentTower = nullptr;

		float money;

	};
}