#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "TowerTypes.hpp"
#include "core/UIElement.hpp"

namespace gep::core::component
{
	class TowerRange;
}

namespace gep::towerdefence
{
	using TowerRange = gep::core::component::TowerRange;
	using TowerType = towertypes::TowerType;
	using UIElement = core::UIElement;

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

		auto UpdateHealth(float delta) noexcept -> void;

		auto BeginUpgrade() noexcept -> void;

		auto NumberPressed(int chosenNum) noexcept -> void;

		auto ConfirmAction() noexcept -> void;

		auto CancelAction() noexcept -> void;

		auto GameOver(const char* text) noexcept -> void;

		auto WaveOver() noexcept -> void;

		auto ContinueGame() noexcept -> void;

		bool gameOver = false;

	private:
		GameManager()
		{
			Start();
		};

		~GameManager() = default;

		auto Start() noexcept -> void;

		auto ChooseTowerToBuild(TowerType towerType) noexcept -> void;
		auto ChooseUpgradeSlot(int chosenSlot) noexcept -> void;
		auto FirstAvailableSlot() noexcept -> int;
		auto FirstOccupiedSlot() noexcept -> int;

		std::vector<glm::vec3> towerPlacements;
		std::vector<TowerRange*> occupiedPlacements;
		std::vector<UIElement*> placementElements;

		int currentSlot;
		int currentPrice;

		TowerRange* currentTower = nullptr;

		int money = 300;
		int health = 200;

		bool isPlacing = false;
		bool isUpgrading = false;

		bool waveOver = false;

	};
}