#pragma once
#include "UIElement.hpp"
#include <vector>
#include <map>

namespace gep::core
{
	class [[nodiscard]] UIManager
	{
	public:
		static auto instance() -> UIManager&
		{
			static UIManager static_instance;
			return static_instance;
		}

		UIManager(const UIManager&) = delete;
		UIManager(UIManager&&) = delete;
		UIManager operator=(const UIManager&) = delete;
		UIManager operator=(UIManager&&) = delete;
	
		auto CreateUIElement(std::string name, glm::vec3 position) noexcept -> UIElement*;

		auto GetUIElement(std::string name) const noexcept -> UIElement*
		{
			if (UI_Elements.contains(name))
				return UI_Elements.at(name);

			return nullptr;
		
		}


	private:
		UIManager() = default;
		~UIManager() = default;

		std::map<std::string, UIElement*> UI_Elements;
	};
}