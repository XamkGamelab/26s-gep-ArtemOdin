#pragma once
#include "core/IComponent.hpp"
#include "core/game_object.hpp"
#include "Enemy.hpp"
#include <vector>

namespace gep::core::component
{

	class [[nodiscard]] Tower : public IComponent
	{

	public:
		Tower(game_object* gameobject);
		~Tower();

		Tower(const Tower&) = delete;
		Tower& operator=(const Tower&) = delete;

		auto Update(float deltaTime) noexcept -> void override;
		auto EnemyRemoved(Enemy* enemy) noexcept -> void
		{
			if (targetEnemy == enemy)
			{
				targetEnemy = nullptr;
			}
		}

		float range = 8.0f;
		float damage = 20.0f;
		float fireRate = 1.0f;

		Enemy* targetEnemy = nullptr;

	private:

		auto Start() noexcept -> void;

		float cooldown = 0.0f;
		
	};


}