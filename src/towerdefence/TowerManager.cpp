#include "TowerManager.hpp"
#include "components/SpriteRenderer.hpp"
#include "core/Scene.hpp"
#include "core/ResourceManager.hpp"
#include "core/game_object.hpp"
#include "components/TowerRange.hpp"
#include "components/Tower.hpp"
#include <SDL3/SDL_log.h>

namespace gep::towerdefence
{
	using game_object = core::game_object;
	using Scene = core::Scene;
	using TowerRange = core::component::TowerRange;
	using SpriteRenderer = core::component::SpriteRenderer;
	using Tower = core::component::Tower;
	using ResourceManager = core::ResourceManager;

	auto TowerManager::Start() noexcept -> void
	{
		const char* texturePath = "assets/textures/awesomeface.png";

		towerConfigs[TowerType::Balanced] = { texturePath, 3.0f, 20.0f, 1.0f, 100, 100, true, false, false};
		towerConfigs[TowerType::Fast] = { texturePath, 2.0f, 5.0f, 0.25f, 150, 150, false, false, true };
		towerConfigs[TowerType::Range] = { texturePath, 5.0f, 100.0f, 5.0f, 150, 200, false, true, false };

	}

	auto TowerManager::Update(float deltaTime) noexcept -> void
	{
		
	}

	auto TowerManager::EnemyRemoved(Enemy* enemy) noexcept -> void
	{
		for (const auto& towerRange : spawnedTowerRanges)
		{
			towerRange->GetTower()->EnemyRemoved(enemy);
		}
	}

	auto TowerManager::SpawnTower(glm::vec3 position, TowerType type) noexcept -> TowerRange*
	{
		TowerConfig* config = &towerConfigs[type];

		//SDL_Log("Spawning Tower of range %f ", config->range);

		game_object* towerObject = Scene::instance().create_gameobject("Tower", position, glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(1.0f));
		SpriteRenderer* towerSprite = towerObject->add_component<SpriteRenderer>();
		renderer::texture* towerTexture = core::ResourceManager::instance().load_texture(config->texturePath);
		if (towerTexture != nullptr)
			towerSprite->set_texture(towerTexture);
		towerSprite->set_color(glm::vec4(0.0f, 1.0f, 0.0f, 1.0f));
		Tower* towerComponent = towerObject->add_component<Tower>(config);



		game_object* towerRangeObject = Scene::instance().create_gameobject("TowerRange", position, glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(1.0f));
		SpriteRenderer* towerRangeSprite = towerRangeObject->add_component<SpriteRenderer>();
		if (towerTexture != nullptr)
			towerRangeSprite->set_texture(towerTexture);
		towerRangeSprite->set_color(glm::vec4(0.0f, 0.0f, 1.0f, 0.1f));
		TowerRange* towerRangeComponent = towerRangeObject->add_component<TowerRange>(towerComponent);

		spawnedTowerRanges.push_back(towerRangeComponent);

		return towerRangeComponent;
	}

	auto TowerManager::RemoveTower(TowerRange* towerRange) noexcept -> void
	{
		SDL_Log("REMOVING TOWER");

		auto start = spawnedTowerRanges.begin();
		auto end = spawnedTowerRanges.end();
		for (auto i = start; i != end; i++)
		{
			TowerRange* spawnTower = *i;
			if (spawnTower == towerRange)
			{
				spawnedTowerRanges.erase(i);
				break;
			}
		}

		Scene::instance().remove_gameobject(towerRange->GetTower()->get_game_object());
		Scene::instance().remove_gameobject(towerRange->get_game_object());

		towerRange->TowerRemoved();

	}

	auto TowerManager::ShowRanges(bool value) noexcept -> void 
	{
		for (const auto& towerRange : spawnedTowerRanges)
		{
			towerRange->ShowRange(value);
		}
	}

	auto TowerManager::StartNewGame() noexcept -> void
	{
		if (spawnedTowerRanges.size() > 0)
		{
			for (auto& tower : spawnedTowerRanges)
			{
				RemoveTower(tower);
			}
			spawnedTowerRanges.clear();
		}
	
	}
}