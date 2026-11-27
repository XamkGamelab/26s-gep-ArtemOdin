#pragma once
#include "../core/IComponent.hpp"
#include "../renderer/texture.hpp"
#include "../core/game_object.hpp"

namespace gep::core::component
{
	using component = core::IComponent;

	class [[nodiscard]] SpriteRenderer: public component
	{
	   public:
		SpriteRenderer(game_object* gameobject);
		~SpriteRenderer();

		SpriteRenderer(const SpriteRenderer&) = delete;
		SpriteRenderer& operator=(const SpriteRenderer&) = delete;

		auto Update(float deltaTime) noexcept -> void override;

	
	};

	
}
