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
		owner->get_transform().set_position(tower->get_game_object()->get_transform().get_position());
		UpdateRange();
		ShowRange(false);
	}

	auto TowerRange::Update(float deltaTime) noexcept -> void
	{

		if (!activated)
			return;


		std::vector<Enemy*> currentEnemies = gep::towerdefence::EnemyManager::instance().GetCurrentEnemies();

		enemiesInRange.clear();

		for (auto* enemy : currentEnemies) 
		{
			float distanceToEnemy = glm::length(enemy->get_game_object()->get_transform().get_position() - owner->get_transform().get_position());
			if (distanceToEnemy <= tower->range) 
			{
				//SDL_Log("Distance to enemy %f", distanceToEnemy);
				enemiesInRange.push_back(enemy);
			}
		}

		Enemy* chosenTarget = nullptr;

		if (!enemiesInRange.empty())
		{
			if (tower->targetFirst) 
			{
				float minDistance = 999.9f;
				int maxIndex = 0;

				for (auto* enemy : enemiesInRange)
				{
					int index = enemy->get_game_object()->get_component<Enemy>()->GetCheckpoint();
					float distance = enemy->get_game_object()->get_component<Enemy>()->DistanceToCheckpoint();

					if (index > maxIndex || (index == maxIndex && distance < minDistance))
					{
						maxIndex = index;
						minDistance = distance;
						chosenTarget = enemy;
					}
				}

			}
			else if (tower->targetLast) 
			{
				float maxDistance = 0.0f;
				int minIndex = 999;

				for (auto* enemy : enemiesInRange)
				{
					int index = enemy->get_game_object()->get_component<Enemy>()->GetCheckpoint();
					float distance = enemy->get_game_object()->get_component<Enemy>()->DistanceToCheckpoint();

					if (index < minIndex || (index == minIndex && distance > maxDistance))
					{
						minIndex = index;
						maxDistance = distance;
						chosenTarget = enemy;
					}
				}
			}
			else if (tower->targetStrong) 
			{
				float maxHealth = 0.0f;

				for (auto* enemy : enemiesInRange)
				{
					float health = enemy->get_game_object()->get_component<Enemy>()->GetHealth();

					if (health > maxHealth)
					{
						maxHealth = health;
						chosenTarget = enemy;
					}
				}
			}
			else 
			{
				chosenTarget = enemiesInRange[0]->get_game_object()->get_component<Enemy>();
			}

			tower->targetEnemy = chosenTarget;
		}
		else
		{
			tower->targetEnemy = nullptr;
		}



	}

	auto TowerRange::UpgradeTower() noexcept -> bool 
	{
		bool upgraded = tower->UpgradeTower();

		UpdateRange();

		return upgraded;
	}

	auto TowerRange::UpdateRange() noexcept -> void
	{

		owner->get_transform().set_scale(glm::vec3(tower->range * 2, tower->range * 2, 1.0f));
	}

	auto TowerRange::ShowRange(bool value) noexcept -> void 
	{
		SpriteRenderer* sr = owner->get_component<SpriteRenderer>();
		glm::vec4 color = sr->Color();

		color.a = value ? 0.2f : 0;

		sr->set_color(color);

	}
	auto TowerRange::GameOver() noexcept -> void
	{
		activated = false;
	}

}