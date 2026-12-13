#include "UIManager.hpp"
#include "Scene.hpp"
#include "game_object.hpp"
#include "UIElement.hpp"

namespace gep::core
{
	auto UIManager::CreateUIElement(std::string name, glm::vec3 position) noexcept ->UIElement*
	{

		game_object* go = Scene::instance().create_gameobject(name, position, glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3{1.0f});
		UIElement* UI_Element = go->add_component<UIElement>();

		UI_Elements[name] = UI_Element;

		return UI_Element;
	}

}