#pragma once
#include "components/Enemy.hpp"
#include "components/TowerRange.hpp"
#include "core/UIElement.hpp"
#include "TowerTypes.hpp"
#include <map>

namespace gep::towerdefence
{
	class [[nodiscard]] TowerManager
	{
		using Enemy = core::component::Enemy;
		using TowerRange = core::component::TowerRange;
		using TowerType = towertypes::TowerType;
		using TowerConfig = towertypes::TowerConfig;
		using UIElement = core::UIElement;

	public:
		static auto instance() -> TowerManager&
		{
			static TowerManager static_instance;
			return static_instance;
		}

		TowerManager(const TowerManager&) = delete;
		TowerManager(TowerManager&&) = delete;
		TowerManager operator=(const TowerManager&) = delete;
		TowerManager operator=(TowerManager&&) = delete;

		auto Update(float deltaTime) noexcept -> void;

		auto UpdateMenu(int money) noexcept -> void;

		auto EnemyRemoved(Enemy* enemy) noexcept -> void;

		auto SpawnTower(glm::vec3 position, TowerType type) noexcept -> TowerRange*;

		auto RemoveTower(TowerRange* towerRange) noexcept -> void;

		auto StartNewGame() noexcept -> void;

		auto ShowRanges(bool value) noexcept -> void;

		auto GetTowerRanges() const noexcept -> std::vector<TowerRange*> 
		{
			return spawnedTowerRanges;
		}

		auto GetTowerPrice(TowerType type) const -> int 
		{
			const TowerConfig* config = &towerConfigs.at(type);

			return config->buildPrice;
		}

	private:
		TowerManager()
		{
			Start();
		};

		~TowerManager() = default;

		auto Start() noexcept -> void;
		auto CreateShopElement(TowerType type, const char* name, glm::vec3 backgroundPos, float offset) noexcept -> void;

		std::map<TowerType, TowerConfig> towerConfigs;
		std::vector<TowerRange*> spawnedTowerRanges;
		UIElement* shopBackGround;
		std::map<TowerType, UIElement*> towerShopElements;

	};
}