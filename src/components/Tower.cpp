#include "Tower.hpp"

namespace gep::core::component
{

	Tower::Tower(game_object* gameobject) : IComponent(gameobject)
	{
		Start();
	}

	Tower::~Tower()
	{
	
	}

	auto Tower::Start() noexcept -> void
	{

	}

	auto Tower::Update(float deltaTime) noexcept -> void
	{
		cooldown += deltaTime;

		if (targetEnemy != nullptr)
		{
			owner->get_transform().LookAt(targetEnemy->get_game_object()->get_transform().get_position());

			if (cooldown >= fireRate)
			{
				targetEnemy->TakeDamage(damage);
				cooldown = 0.0f;
			}
		}
	}

}