#pragma once
#include "core/IComponent.hpp"
#include "core/game_object.hpp"
#include "towerdefence/EnemyTypes.hpp"
#include <vector>

namespace gep::core::component
{

	class [[nodiscard]] Enemy : public IComponent
	{
		using EnemyType = gep::towerdefence::enemytypes::EnemyType;
		using EnemyConfig = gep::towerdefence::enemytypes::EnemyConfig;

	public:
		Enemy(game_object* gameobject, const EnemyConfig& enemyConfig);
		~Enemy();

		Enemy(const Enemy&) = delete;
		Enemy& operator=(const Enemy&) = delete;

		auto Update(float deltaTime) noexcept -> void override;

	private:

		auto Start() noexcept -> void;

		glm::vec3 currentCheckpoint;
		float health = 1.0f;
		float moveSpeed = 1.0f;
		EnemyConfig config;

		int currentCheckpointIndex = 0;
	};


}