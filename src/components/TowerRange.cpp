#include "TowerRange.hpp"
#include "SpriteRenderer.hpp"
#include "towerdefence/EnemyManager.hpp"
#include "core/ResourceManager.hpp"

namespace gep::core::component
{

	TowerRange::TowerRange(game_object* gameobject, Tower* tower) : IComponent(gameobject), tower(tower)
	{
		Start();
	}

	TowerRange::~TowerRange()
	{
	
	}

	auto TowerRange::Start() noexcept -> void
	{
		UpdateRange();
	}

	auto TowerRange::Update(float deltaTime) noexcept -> void
	{
		owner->get_transform().set_position(tower->get_game_object()->get_transform().get_position());

		std::vector<Enemy*> currentEnemies = gep::towerdefence::EnemyManager::instance().GetCurrentEnemies();

		enemiesInRange.clear();

		for (auto* enemy : currentEnemies) 
		{
			float distanceToEnemy = glm::distance(owner->get_transform().get_position(), enemy->get_game_object()->get_transform().get_position());
			if (distanceToEnemy <= tower->range) 
			{
				enemiesInRange.push_back(enemy);
			}
		}

		if (!enemiesInRange.empty())
		{
			tower->targetEnemy = enemiesInRange[0]->get_game_object()->get_component<Enemy>();
		}
		else
		{
			tower->targetEnemy = nullptr;
		}

	}

	auto TowerRange::UpdateRange() noexcept -> void
	{
		owner->get_transform().set_scale(glm::vec3(tower->range, tower->range, 1.0f));
	}

}