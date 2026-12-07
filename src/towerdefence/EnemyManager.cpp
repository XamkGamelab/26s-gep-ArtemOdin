#include "EnemyManager.hpp"
#include "components/SpriteRenderer.hpp"
#include "core/Scene.hpp"
#include "core/game_object.hpp"
#include <random>

namespace gep::towerdefence
{
	auto EnemyManager::Start() noexcept -> void
	{
		pathCheckpoints =
		{
			 glm::vec3(-1.0f, -1.0f, 0.0f),
			 glm::vec3(1.0f, 1.0f, 0.0f),
			 glm::vec3(2.0f, -1.0f, 0.0f),

		};

		spawnPoint = pathCheckpoints[0];
		enemyConfigs[EnemyType::Normal] = { 100.0f, 1.0f, glm::vec4(1.0f, 0.0f, 0.0f, 1.0f) };
		enemyConfigs[EnemyType::Fast] = { 50.0f, 2.0f, glm::vec4(0.0f, 1.0f, 0.0f, 1.0f) };
		enemyConfigs[EnemyType::Tank] = { 200.0f, 0.5f, glm::vec4(0.0f, 0.0f, 1.0f, 1.0f) };

		SetWave();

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
		}

		if (enemiesLeft <= 0 && wave < 5) 
		{
			wave++;
			waveDone = false;
			enemyCount += static_cast<int>(enemyCount * enemyCountRate);
			SetWave();
		}
	}

}