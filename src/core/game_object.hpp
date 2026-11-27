#pragma once
#include "IComponent.hpp"
#include <memory>
#include <string>
#include <vector>

namespace gep::core
{
	class [[nodiscard]] game_object
	{

	    public:
	       game_object(std::string objectname)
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

		 auto get_object_name() const noexcept -> const std::string&
		 {
			 return name;
		 }

	    private:
		 std::vector<std::unique_ptr<IComponent>> components;
		 std::string name;
	};

	template <component_type T, typename... Args>
	inline auto game_object::add_component(Args&&... args) -> T*
	{
		std::unique_ptr<T> component = std::make_unique<T>(this, std::move(args)...);

		T* pointer = component.get();

		components.push_back(std::move(component));

		return pointer;

	}

	template <component_type T>
	inline auto game_object::add_component() -> T*
	{
		std::unique_ptr<T> component = std::make_unique<T>(this);

		T* pointer = component.get();

		components.push_back(std::move(component));

		return pointer;

	}

	template <component_type T>
	inline auto game_object::get_component() -> T*
	{
		for (auto& component : components)
		{
			T* pointer = dynamic_cast<T*>(component.get());

			if (pointer != nullptr)
				return pointer;
			
		}

		return nullptr;
	}

}
