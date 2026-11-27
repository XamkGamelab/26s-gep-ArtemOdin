#pragma once
#include <concepts>

namespace gep::core 
{
	class game_object;

	class  IComponent
	{
	    public:
		   IComponent(game_object* gameobject)
		   {
			 owner = gameobject;
		   }
		 virtual ~IComponent() = default;
		 virtual auto Update(float deltaTime) noexcept -> void {};
		 
		 game_object* get_game_object() const
		 {
			 return owner;
		 }

		protected: 
			game_object* owner = nullptr;

	};
	template <typename T>
	concept component_type = std::derived_from<T, IComponent>;

}