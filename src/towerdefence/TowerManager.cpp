#include "TowerManager.hpp"
#include "components/SpriteRenderer.hpp"
#include "core/Scene.hpp"
#include "core/ResourceManager.hpp"
#include "core/game_object.hpp"
#include "components/TowerRange.hpp"
#include "components/Tower.hpp"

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

	}

	auto TowerManager::Update(float deltaTime) noexcept -> void
	{
		
	}

	auto TowerManager::EnemyRemoved(Enemy* enemy) noexcept -> void
	{
		for (const auto& tower : spawnedTowers)
		{
			tower->EnemyRemoved(enemy);
		}
	}

	auto TowerManager::SpawnTower(glm::vec3 position) noexcept -> void
	{
		game_object* towerObject = Scene::instance().create_gameobject("Tower", position, glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(1.0f));
		SpriteRenderer* towerSprite = towerObject->add_component<SpriteRenderer>();
		towerSprite->set_color(glm::vec4(0.0f, 1.0f, 0.0f, 1.0f));
		Tower* towerComponent = towerObject->add_component<Tower>();

		game_object* towerRangeObject = Scene::instance().create_gameobject("TowerRange", position, glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3(1.0f));
		SpriteRenderer* towerRangeSprite = towerRangeObject->add_component<SpriteRenderer>();
		towerRangeSprite->set_color(glm::vec4(1.0f, 0.0f, 0.0f, 0.3f));
		TowerRange* towerRangeComponent = towerRangeObject->add_component<TowerRange>(towerComponent);

		spawnedTowers.push_back(towerComponent);
	}

}