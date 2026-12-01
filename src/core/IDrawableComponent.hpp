#pragma once
#include "IComponent.hpp"
#include "../renderer/camera.hpp"


namespace gep::core
{

	class  IDrawableComponent : public IComponent
	{
	   public:
		virtual ~IDrawableComponent() = default;

		IDrawableComponent(game_object* gameobject) : IComponent(gameobject){}

		virtual auto Draw(const renderer::camera* camera) noexcept -> void {};
			

	};

	
}
