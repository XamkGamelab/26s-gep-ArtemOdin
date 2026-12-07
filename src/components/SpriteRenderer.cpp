#include "SpriteRenderer.hpp"
#include "renderer/renderer_2d.hpp"
#include <SDL3/SDL_log.h>

namespace gep::core::component
{

	SpriteRenderer::~SpriteRenderer()
	{

	}

	auto SpriteRenderer::Update(float deltaTime) noexcept -> void
	{

	}

	auto SpriteRenderer::Draw(const renderer::camera* camera) noexcept -> void
	{
		//SDL_Log("Drawing SpriteRenderer of %s", owner->get_name().c_str());


		gep::renderer::renderer_2d::instance().draw_quad(camera,sprite_texture, owner->get_transform(), color, size);
	}

	auto SpriteRenderer::set_color(const glm::vec4& value) noexcept -> void
	{
		color = value;
	}

	auto SpriteRenderer::set_size(const glm::vec2& value) noexcept -> void
	{
		size = value;
	}

	auto SpriteRenderer::set_texture(renderer::texture* value) noexcept -> void
	{
		sprite_texture = value;
	}

	auto SpriteRenderer::set_layer(int value) noexcept -> void
	{
		layer = value;
	}

	auto SpriteRenderer::remove_texture() noexcept -> void
	{
		sprite_texture = nullptr;
	}
}