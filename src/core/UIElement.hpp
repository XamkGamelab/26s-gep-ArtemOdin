#pragma once
#include <glm/glm.hpp>
#include <SDL3_ttf/SDL_ttf.h>
#include "IComponent.hpp"
#include "components/SpriteRenderer.hpp"
#include <vector>

namespace gep::core
{
	using SpriteRenderer = component::SpriteRenderer;

	class [[nodiscard]] UIElement : public IComponent
	{
	public:

		UIElement(game_object* gameobject);
		~UIElement();

		UIElement(const UIElement&) = delete;
		UIElement& operator=(const UIElement&) = delete;

		auto CreateImage(const char* texturePath, glm::vec4 color, glm::vec3 offset, glm::vec3 scale, glm::vec2 size) noexcept -> void;
		auto CreateText(const char* text, SDL_Color color, glm::vec3 offset, float scale) noexcept -> void;

		auto ChangeImage(const char* texturePath) noexcept -> void;
		auto ChangeText(const char* text) noexcept -> void;

		auto SetActive(bool value) noexcept -> void;
		auto SetInteractable(bool value) noexcept -> void;

	private:
		SpriteRenderer* ElementImage = nullptr;
		glm::vec3 imageScale;
		glm::vec2 imageSize;

		SpriteRenderer* ElementText = nullptr;
		float textScale;
		SDL_Color textColor;

		TTF_Font* textFont = nullptr;
		std::unique_ptr<renderer::texture> textTexture;

	};
}