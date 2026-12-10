#pragma once
#include "IComponent.hpp"
#include "IDrawableComponent.hpp"
#include <memory>
#include <string>
#include <vector>
#include <utility>
#include "transform.hpp"

namespace gep::core
{
	class [[nodiscard]] game_object
	{

	    public:
	       game_object(std::string objectname, glm::vec3 position, glm::quat rotation, glm::vec3 scale) 
			   : Transform(position, rotation, scale)
		   {
			  name = objectname;
		   }

		 template <component_type T, typename... Args>
		 auto add_component(Args&&... args) -> T*;
		 template <component_type T>
		 auto add_component() -> T*;

		 template <typename T, typename... Args>
		 auto add_component(Args&&... args) -> T*;
		 template <typename T>
		 auto add_component() -> T*;

		 template <component_type T>
		 auto get_component() -> T*;

		 auto get_name() const noexcept -> const std::string&
		 {
			 return name;
		 }

		 auto get_transform() noexcept -> transform&
		 {
			 return Transform;
		 }

		 auto Update(float deltaTime) noexcept
		 {
			 for (const auto& component : components)
			 {
				 component->Update(deltaTime);
			 }

			 for (const auto& component : drawableComponents)
			 {
				 component->Update(deltaTime);
			 }
		 }

		 auto Draw(const renderer::camera* camera, float deltaTime) noexcept
		 {
			 for (const auto& component : drawableComponents)
			 {
				 component->Draw(camera);
			 }
		 }

		 bool toRemove = false;

	    private:
		 std::vector<std::unique_ptr<IComponent>> components;
		 std::vector<std::unique_ptr<IDrawableComponent>> drawableComponents;
		 std::string name;
		 transform Transform;
	};

	template <component_type T, typename... Args>
	inline auto game_object::add_component(Args&&... args) -> T*
	{
		std::unique_ptr<T> component = std::make_unique<T>(this, std::forward<Args>(args)...);

		T* pointer = component.get();

		if constexpr (std::derived_from<T, IDrawableComponent>)
		{
			drawableComponents.push_back(std::move(component));
		}
		else
		{
			components.push_back(std::move(component));
		}

		return pointer;

	}

	template <component_type T>
	inline auto game_object::add_component() -> T*
	{
		std::unique_ptr<T> component = std::make_unique<T>(this);

		T* pointer = component.get();

		if constexpr(std::derived_from<T, IDrawableComponent>)
		{
			drawableComponents.push_back(std::move(component));
		}
		else
		{
			components.push_back(std::move(component));
		}

		return pointer;

	}

	template <component_type T>
	inline auto game_object::get_component() -> T*
	{
		if constexpr (std::derived_from<T, IDrawableComponent>)
		{
			for (auto& component : drawableComponents)
			{
				T* pointer = dynamic_cast<T*>(component.get());

				if (pointer != nullptr)
					return pointer;

			}
		}
		else 
		{
			for (auto& component : components)
			{
				T* pointer = dynamic_cast<T*>(component.get());

				if (pointer != nullptr)
					return pointer;

			}
		}

		return nullptr;
	}

}
