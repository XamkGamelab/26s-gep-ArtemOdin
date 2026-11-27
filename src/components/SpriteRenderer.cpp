#include "SpriteRenderer.hpp"
#include <SDL3/SDL_log.h>

namespace gep::core::component
{
	SpriteRenderer::SpriteRenderer(game_object* gameobject) : IComponent(gameobject)
	{
		
	}


	SpriteRenderer::~SpriteRenderer()
	{

	}

	auto SpriteRenderer::Update(float deltaTime) noexcept -> void
	{
		SDL_Log("Updating SpriteRenderer of %s", owner->get_object_name().c_str());
	}
}