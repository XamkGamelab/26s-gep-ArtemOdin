#include "UIElement.hpp"
#include "components/SpriteRenderer.hpp"
#include "renderer/texture.hpp"
#include "ResourceManager.hpp"
#include "Scene.hpp"
#include "game.hpp"

gep::core::UIElement::UIElement(game_object* gameobject) : IComponent(gameobject)
{
	textFont = gep::game::textFont;
}

gep::core::UIElement::~UIElement()
{
	if(ElementText)
	   Scene::instance().remove_gameobject(ElementText->get_game_object());

	if (ElementImage)
		Scene::instance().remove_gameobject(ElementImage->get_game_object());
}

auto gep::core::UIElement::CreateImage(const char* texturePath, glm::vec4 color, glm::vec3 offset, glm::vec3 scale, glm::vec2 size) noexcept -> void
{
	game_object* go = Scene::instance().create_gameobject("Image", owner->get_transform().get_position() + offset, glm::quat(1.0f, 0.0f, 0.0f, 0.0f), scale);

	SpriteRenderer* sr = go->add_component<SpriteRenderer>(10);

	ElementImage = sr;

	ElementImage->set_color(color);

	imageScale = scale;

	imageSize = size;

	ChangeImage(texturePath);
}

auto gep::core::UIElement::CreateText(const char* text, SDL_Color color, glm::vec3 offset, float scale) noexcept -> void
{	
	game_object* go = Scene::instance().create_gameobject("Text", owner->get_transform().get_position() + offset, glm::quat(1.0f, 0.0f, 0.0f, 0.0f), glm::vec3{ 1.0f });

	SpriteRenderer* sr = go->add_component<SpriteRenderer>(11);

	ElementText = sr;

	textScale = scale;

	textColor = color;

	ChangeText(text);
}

auto gep::core::UIElement::ChangeImage(const char* texturePath) noexcept -> void
{
	ElementImage->set_size(imageSize);

	if (texturePath == nullptr)
		return;

	renderer::texture* texture = ResourceManager::instance().load_texture(texturePath);
	if (texture != nullptr)
		ElementImage->set_texture(texture);
}

auto gep::core::UIElement::ChangeText(const char* text) noexcept -> void
{
	SDL_Surface* surface = TTF_RenderText_Blended(textFont, text, 0, textColor);

	ElementText->set_color(glm::vec4{ 1.0f });

	float aspect = static_cast<float>(surface->w) / static_cast<float>(surface->h);

	ElementText->set_size(glm::vec2{ textScale * aspect, textScale });

	textTexture = std::make_unique<renderer::texture>(surface);

	if (textTexture != nullptr)
		ElementText->set_texture(textTexture.get());
}


auto gep::core::UIElement::SetActive(bool value) noexcept -> void
{
	if(ElementImage != nullptr)
	{
		glm::vec4 color = ElementImage->Color();
		color.a = value ? 1.0f : 0.0f;
		ElementImage->set_color(color);
	}

	if (ElementText != nullptr)
	{
		glm::vec4 color = ElementText->Color();
		color.a = value ? 1.0f : 0.0f;
		ElementText->set_color(color);
	}
}

auto gep::core::UIElement::SetInteractable(bool value) noexcept -> void
{
	if (ElementImage != nullptr)
	{
		glm::vec4 color = ElementImage->Color();
		color.a = value ? 1.0f : 0.3f;
		ElementImage->set_color(color);
	}

	if (ElementText != nullptr)
	{
		glm::vec4 color = ElementText->Color();
		color.a = value ? 1.0f : 0.3f;
		ElementText->set_color(color);
	}
}
