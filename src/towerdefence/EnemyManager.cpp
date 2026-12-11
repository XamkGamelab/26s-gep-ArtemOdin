#include "EnemyManager.hpp"
#include "components/SpriteRenderer.hpp"
#include "core/Scene.hpp"
#include "core/game_object.hpp"
#include "TowerManager.hpp"
#include "GameManager.hpp"
#include <random>
#include <SDL3/SDL_log.h>

namespace gep::towerdefence
{
	auto EnemyManager::Start() noexcept -> void
	{
		pathCheckpoints =
		{
			glm::vec3(-6.5f, 0.5f, 0.0f),
			glm::vec3(-3.5f, 0.5f, 0.0f),
			glm::vec3(-3.5f,  3.0f, 0.0f),
			glm::vec3(-1.5f,  3.0f, 0.0f),
			glm::vec3(-1.5f, -1.0f, 0.0f),
			glm::vec3(1.0f, -1.0f, 0.0f),
			glm::vec3(1.0f,  2.5f, 0.0f),
			glm::vec3(3.5f,  2.5f, 0.0f),
			glm::vec3(3.5f, 0.5f, 0.0f),
			glm::vec3(10.0f, 0.5f, 0.0f),
		};

		spawnPoint = pathCheckpoints[0];
		const char* texturePath = "assets/textures/awesomeface.png";
		enemyConfigs[EnemyType::Normal] = { texturePath, 100.0f, 0.5f, glm::vec4(0.0f, 1.0f, 0.0f, 1.0f), 50 };
		enemyConfigs[EnemyType::Fast] = { texturePath, 50.0f, 1.0f, glm::vec4(0.0f, 0.0f, 1.0f, 1.0f), 100 };
		enemyConfigs[EnemyType::Tank] = { texturePath, 200.0f, 0.3f, glm::vec4(1.0f, 0.0f, 0.0f, 1.0f), 150 };

	}

	auto EnemyManager::SetWave() noexcept -> void
	{
		normalCount = static_cast<int>(enemyCount * normalRate);
		fastCount = static_cast<int>(enemyCount * fastRate);
		tankCount = static_cast<int>(enemyCount * tankRate);

		waveset.clear();

		for (int i = 0; i < normalCount; ++i)
		{
			waveset.push_back(enemyConfigs[EnemyType::Normal]);
		}

		for (int i = 0; i < fastCount; ++i)
		{
			waveset.push_back(enemyConfigs[EnemyType::Fast]);
		}

		for (int i = 0; i < tankCount; ++i)
		{
			waveset.push_back(enemyConfigs[EnemyType::Tank]);
		}

		leftToSpawn = normalCount + fastCount + tankCount;
		enemiesLeft = leftToSpawn;
	}

	auto EnemyManager::Update(float deltaTime) noexcept -> void
	{
		if (waveDone)
			return;

		spawnTimer += deltaTime;

		if (spawnTimer >= spawnInterval && leftToSpawn > 0)
		{
			SDL_Log("Spawning enemy");
			spawnTimer = 0.0f;
			leftToSpawn--;

			static std::random_device rd;
			static std::mt19937 gen(rd());

			int randomIndex = std::uniform_int_distribution<int>(0, static_cast<int>(waveset.size()) - 1)(gen);

			auto& scene = gep::core::Scene::instance();
			gep::core::game_object* enemy = scene.create_gameobject("Enemy", spawnPoint, glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(1.0f));
			enemy->add_component<gep::core::component::SpriteRenderer>();
			enemy->add_component<gep::core::component::Enemy>(waveset[randomIndex]);
			spawnInterval = std::uniform_real_distribution<float>(spawnDelayMin, spawnDelayMax)(gen);

			spawnedEnemies.push_back(enemy->get_component<gep::core::component::Enemy>());

		}
	}

	auto EnemyManager::EnemyDefeated(Enemy* enemy) noexcept -> void
	{
		if (GameManager::instance().gameOver)
			return;

		enemiesLeft--;

		GameManager::instance().UpdateMoney(enemy->GetReward());

		auto& towerManager = TowerManager::instance();
		towerManager.EnemyRemoved(enemy);


		auto start = spawnedEnemies.begin();
		auto end = spawnedEnemies.end();
		for (auto i = start; i != end; i++)
		{
			Enemy* spawnedEnemy = *i;
			if (spawnedEnemy == enemy) 
			{
				spawnedEnemies.erase(i);
				break;
			}
		}

		auto& scene = gep::core::Scene::instance();
		scene.remove_gameobject(enemy->get_game_object());

		if (enemiesLeft <= 0 && !GameManager::instance().gameOver)
		{
			waveDone = true;
			GameManager::instance().WaveOver();
		}
	}

	auto EnemyManager::DeleteEnemy(Enemy* enemy) noexcept -> void
	{
		SDL_Log("REMOVING ENEMY");

		enemiesLeft--;

		auto& towerManager = TowerManager::instance();
		towerManager.EnemyRemoved(enemy);


		auto start = spawnedEnemies.begin();
		auto end = spawnedEnemies.end();
		for (auto i = start; i != end; i++)
		{
			Enemy* spawnedEnemy = *i;
			if (spawnedEnemy == enemy)
			{
				spawnedEnemies.erase(i);
				break;
			}
		}

		auto& scene = gep::core::Scene::instance();
		scene.remove_gameobject(enemy->get_game_object());
	}

	auto EnemyManager::StartNextWave() noexcept -> void
	{
	   
		if (wave < 5)
		{
			wave++;
			SetWave();
			waveDone = false;
			enemyCount += static_cast<int>(enemyCount * enemyCountRate);
		}
		else 
		{
			GameManager::instance().GameOver();
		}

	}
	auto EnemyManager::StartNewGame() noexcept -> void
	{
		if(spawnedEnemies.size() > 0)
		{
			for (auto& enemy : spawnedEnemies)
			{
				DeleteEnemy(enemy);
			}
			enemiesLeft = 0;
			spawnedEnemies.clear();
		}


		wave = 0;
		StartNextWave();

	}

	auto EnemyManager::GameOver() noexcept -> void
	{
	    for(auto& enemy : spawnedEnemies)
		{
			enemy->GameOver();
		}

		waveDone = true;
	}

}