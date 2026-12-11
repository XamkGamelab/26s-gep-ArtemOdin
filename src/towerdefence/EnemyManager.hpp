#pragma once
#include "components/Enemy.hpp"
#include "EnemyTypes.hpp"
#include <map>

namespace gep::towerdefence
{
	class [[nodiscard]] EnemyManager
	{
		using EnemyType = towerdefence::enemytypes::EnemyType;
		using EnemyConfig = towerdefence::enemytypes::EnemyConfig;
		using Enemy = core::component::Enemy;

	   public:
		static auto instance() -> EnemyManager&
		{
			static EnemyManager static_instance;
			return static_instance;
		}

		EnemyManager(const EnemyManager&) = delete;
		EnemyManager(EnemyManager&&) = delete;
		EnemyManager operator=(const EnemyManager&) = delete;
		EnemyManager operator=(EnemyManager&&) = delete;

		auto Update(float deltaTime) noexcept -> void;
		
		auto GetCurrentEnemies() const noexcept -> const std::vector<Enemy*>& { return spawnedEnemies; }

		auto StartNextWave() noexcept -> void;

		auto StartNewGame() noexcept -> void;

		auto EnemyDefeated(Enemy* enemy) noexcept -> void;

		auto DeleteEnemy(Enemy* enemy) noexcept -> void;

		auto GameOver() noexcept -> void;

		std::vector<glm::vec3> pathCheckpoints;

		glm::vec3 spawnPoint;

		bool waveDone = false;

	private:
		EnemyManager() 
		{
			Start();
		};

		~EnemyManager() = default;

		int wave = 0;
		int enemyCount = 6;
		float enemyCountRate = 0.1f;
		float spawnDelayMin = 1.0f;
		float spawnDelayMax = 3.0f;

		int leftToSpawn = 0;
		int enemiesLeft = 0;

		float normalRate = 0.5f;
		float fastRate = 0.3f;
		float tankRate = 0.2f;

		int normalCount;
		int fastCount;
		int tankCount;

		float spawnInterval = 1.0f;
		float spawnTimer = 0.0f;

		auto Start() noexcept -> void;

		auto SetWave() noexcept -> void;
	
		std::map<EnemyType, EnemyConfig> enemyConfigs;
		std::vector<EnemyConfig> waveset;

		std::vector<Enemy*> spawnedEnemies;
	};
}