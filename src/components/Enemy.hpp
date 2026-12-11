#pragma once
#include "core/IComponent.hpp"
#include "core/game_object.hpp"
#include "towerdefence/EnemyTypes.hpp"
#include <vector>

namespace gep::core::component
{

	class [[nodiscard]] Enemy : public IComponent
	{
		using EnemyType = towerdefence::enemytypes::EnemyType;
		using EnemyConfig = towerdefence::enemytypes::EnemyConfig;

	public:
		Enemy(game_object* gameobject, const EnemyConfig& enemyConfig);
		~Enemy();

		Enemy(const Enemy&) = delete;
		Enemy& operator=(const Enemy&) = delete;

		auto Update(float deltaTime) noexcept -> void override;
		auto TakeDamage(float damage) noexcept -> void;
		auto GetHealth() const noexcept -> float { return health; }
		auto GetCheckpoint() const noexcept -> int { return currentCheckpointIndex; }
		auto GetReward() const noexcept -> int { return reward; }
		float DistanceToCheckpoint() const noexcept
		{
			return distance(owner->get_transform().get_position(), currentCheckpoint);
		}
		auto GameOver() noexcept -> void;

	private:

		auto Start() noexcept -> void;

		glm::vec3 currentCheckpoint;
		float health = 1.0f;
		float moveSpeed = 1.0f;
		int reward;
		int damage = 50;
		EnemyConfig config;

		int currentCheckpointIndex = 0;
		bool gameOver = false;
	};


}