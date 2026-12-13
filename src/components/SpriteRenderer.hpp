#pragma once
#include "core/IDrawableComponent.hpp"
#include "renderer/texture.hpp"
#include "renderer/camera.hpp"
#include "core/game_object.hpp"
#include <vector>

namespace gep::core::component
{

	class [[nodiscard]] SpriteRenderer: public IDrawableComponent
	{
	   public:
		   SpriteRenderer(game_object* gameobject, int layer);
		~SpriteRenderer();

		SpriteRenderer(const SpriteRenderer&) = delete;
		SpriteRenderer& operator=(const SpriteRenderer&) = delete;

		auto Update(float deltaTime) noexcept -> void override;
		auto Draw(const renderer::camera* camera) noexcept -> void override;

		auto set_texture(renderer::texture* value) noexcept -> void;
		auto remove_texture() noexcept -> void;

		auto set_color(const glm::vec4& value) noexcept -> void;
		auto set_size(const glm::vec2& value) noexcept -> void;
		auto set_layer(int value) noexcept -> void;

		auto Color() const noexcept -> glm::vec4 
		{
			return color;
		}

		auto Layer() const noexcept -> int
		{
			return renderlayer;
		}

	   private:
		   renderer::texture* sprite_texture = nullptr;
		   glm::vec4 color{ 1.0f };
		   glm::vec2 size{ 1.0f };
		   int renderlayer = 0;
	};

	
}
