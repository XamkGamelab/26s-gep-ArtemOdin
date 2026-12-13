#include "Enemy.hpp"
#include "SpriteRenderer.hpp"
#include "towerdefence/EnemyManager.hpp"
#include "towerdefence/GameManager.hpp"
#include "core/ResourceManager.hpp"
#include "renderer/texture.hpp"

namespace gep::core::component
{

	Enemy::Enemy(game_object* gameobject, const EnemyConfig& enemyConfig) : IComponent(gameobject), config(enemyConfig)
	{
		Start();
	}


	auto Enemy::Start() noexcept -> void
	{
		currentCheckpoint = towerdefence::EnemyManager::instance().pathCheckpoints[currentCheckpointIndex];
		health = config.health;
		moveSpeed = config.speed;
		reward = config.reward;
		renderer::texture* enemyTexture = ResourceManager::instance().load_texture(config.texturePath);

		if(enemyTexture != nullptr)
		 owner->get_component<SpriteRenderer>()->set_texture(enemyTexture);

		owner->get_component<SpriteRenderer>()->set_color(config.color);
		owner->get_component<SpriteRenderer>()->set_size(glm::vec2{ 1.0f, 1.0f });
	}

	Enemy::~Enemy()
	{

	}

	auto Enemy::Update(float deltaTime) noexcept -> void
	{
		if (gameOver)
			return;

		owner->get_component<SpriteRenderer>()->set_color(glm::mix(config.color, glm::vec4{1.0f, 0.0f, 0.0f, 1.0f}, 1.0f - health / config.health));

		if (distance(owner->get_transform().get_position(), currentCheckpoint) > 0.1f)
		{
			glm::vec3 direction = glm::normalize(currentCheckpoint - owner->get_transform().get_position());
			owner->get_transform().set_position(owner->get_transform().get_position() + direction * moveSpeed * deltaTime);
			owner->get_transform().LookAt(currentCheckpoint);
		}
		else
		{
			currentCheckpointIndex++;
			if (currentCheckpointIndex >= towerdefence::EnemyManager::instance().pathCheckpoints.size())
			{
				if(!towerdefence::GameManager::instance().gameOver)
				{
					towerdefence::EnemyManager::instance().DeleteEnemy(this);
					towerdefence::GameManager::instance().UpdateHealth(-damage);
				}

				//SDL_Log("GAME OVER");
			}
			else 
			{
				currentCheckpoint = towerdefence::EnemyManager::instance().pathCheckpoints[currentCheckpointIndex];
			}

		}
	}

	auto Enemy::TakeDamage(float damage) noexcept -> void
	{
		//SDL_Log("Enemy damaged");
		health -= damage;

		if (health <= 0.0f)
		{
			towerdefence::GameManager::instance().UpdateMoney(reward);
			towerdefence::EnemyManager::instance().EnemyDefeated(this);
			//DL_Log("Enemy removed");
		}
	}

	auto Enemy::GameOver() noexcept -> void
	{
		gameOver = true;
	}
}