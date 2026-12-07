#pragma once

namespace gep::towerdefence::enemytypes 
{
	enum class EnemyType {
		Normal,
		Fast,
		Tank
	};

	struct EnemyConfig
	{
		float health;
		float speed;
		glm::vec4 color;
	};
}