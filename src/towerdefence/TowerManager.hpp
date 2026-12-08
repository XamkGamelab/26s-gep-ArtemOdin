#pragma once
#include "components/Enemy.hpp"
#include "components/Tower.hpp"
#include <map>

namespace gep::towerdefence
{
	class [[nodiscard]] TowerManager
	{
		using Enemy = core::component::Enemy;
		using Tower = core::component::Tower;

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

		auto EnemyRemoved(Enemy* enemy) noexcept -> void;

		auto SpawnTower(glm::vec3 position) noexcept -> void;

	private:
		TowerManager()
		{
			Start();
		};

		~TowerManager() = default;

		auto Start() noexcept -> void;

		std::vector<Tower*> spawnedTowers;
	};
}