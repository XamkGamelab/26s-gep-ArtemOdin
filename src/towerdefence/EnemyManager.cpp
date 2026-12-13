#include "EnemyManager.hpp"
#include "components/SpriteRenderer.hpp"
#include "core/Scene.hpp"
#include "core/UIManager.hpp"
#include "core/game_object.hpp"
#include "core/ResourceManager.hpp"
#include "TowerManager.hpp"
#include "GameManager.hpp"
#include <random>
#include <SDL3/SDL_log.h>

namespace gep::towerdefence
{
	using UIManager = core::UIManager;

	auto EnemyManager::Start() noexcept -> void
	{
		pathCheckpoints =
		{
			glm::vec3(-9.5f,  2.8f, 0.0f),
			glm::vec3(-6.0f,  2.8f, 0.0f),
			glm::vec3(-6.0f, -2.8f, 0.0f),
			glm::vec3(-2.8f, -2.8f, 0.0f),
			glm::vec3(-2.8f,  1.3f, 0.0f),
			glm::vec3(0.5f,  1.3f, 0.0f),
			glm::vec3(0.5f, -2.8f, 0.0f),
			glm::vec3(4.0f, -2.8f, 0.0f),
			glm::vec3(4.0f,  2.8f, 0.0f),
			glm::vec3(9.5f,  2.8f, 0.0f),
		};

		spawnPoint = pathCheckpoints[0];

		enemyConfigs[EnemyType::Normal] = { "assets/textures/enemies/Balanced.png", 100.0f, 1.8f, glm::vec4(0.2f, 0.8f, 0.2f, 1.0f), 15};
		enemyConfigs[EnemyType::Fast] = { "assets/textures/enemies/Fast.png", 55.0f, 3.2f, glm::vec4(0.2f, 0.6f, 1.0f, 1.0f), 20};
		enemyConfigs[EnemyType::Tank] = { "assets/textures/enemies/Strong.png", 240.0f, 1.0f,glm::vec4(0.9f, 0.5f, 0.1f, 1.0f), 35};

		core::UIElement* MoneyText = UIManager::instance().CreateUIElement("WaveWindow", glm::vec3{ 0.0f, 3.5f, 0.0f });

		MoneyText->CreateText("WAVE: 0", SDL_Color{ 0, 0,255,255 }, glm::vec3{ 0.0f }, 0.5f);

		for(glm::vec3 movePoint : pathCheckpoints)
		{
			core::game_object* pathCircle = core::Scene::instance().create_gameobject("Circle", movePoint, glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3{ 0.3f });

			core::component::SpriteRenderer* sr = pathCircle->add_component<core::component::SpriteRenderer>(-1);
		
			sr->set_texture(core::ResourceManager::instance().load_texture("assets/textures/towers/TowerRange.png"));

			sr->set_color(glm::vec4{ 0.0f,0.0f,0.0f,0.5f });
		}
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
			enemy->add_component<gep::core::component::SpriteRenderer>(0);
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
			if (wave < 5) 
			{
				waveDone = true;
				GameManager::instance().WaveOver();
			}
			else
			{
				GameManager::instance().GameOver("YOU WON! PRESS SPACE TO RESTART");
			
			}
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

		if (enemiesLeft <= 0 && !GameManager::instance().gameOver)
		{
			waveDone = true;
			GameManager::instance().WaveOver();
		}
	}

	auto EnemyManager::StartNextWave() noexcept -> void
	{
	   
		if (wave < 5)
		{
			wave++;
			UIManager::instance().GetUIElement("WaveWindow")->ChangeText(("WAVE: " + std::to_string(wave)).c_str());
			SetWave();
			waveDone = false;
			enemyCount += static_cast<int>(enemyCount * enemyCountRate);
		}
		else 
		{
			GameManager::instance().GameOver("YOU WON! PRESS SPACE TO RESTART");
		}

	}
	auto EnemyManager::StartNewGame() noexcept -> void
	{
		if(spawnedEnemies.size() > 0)
		{
			int size = spawnedEnemies.size();
			std::vector<Enemy*> enemies = spawnedEnemies;
			for(int i = 0; i < size; i++)
			{
				SDL_Log("CLEARING AN ENEMY");
				DeleteEnemy(enemies[i]);
			}
			enemiesLeft = 0;
			spawnedEnemies.clear();
		}

		enemyCount = 6;
		wave = 0;
		UIManager::instance().GetUIElement("WaveWindow")->ChangeText("WAVE: 0");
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