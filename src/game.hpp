#pragma once

#include <glad/gl.h>

#include <string>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <SDL3_image/SDL_image.h>

#include <glm/glm.hpp>
#include <glm/fwd.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "input/input_system.hpp"
#include "time/time_system.hpp"
#include "core/ResourceManager.hpp"
#include "core/Scene.hpp"
#include "towerdefence/EnemyManager.hpp"
#include "towerdefence/TowerManager.hpp"
#include "towerdefence/GameManager.hpp"
#include "towerdefence/TowerTypes.hpp"

#include "renderer/renderer_2d.hpp"
#include "renderer/texture.hpp"
#include "core/transform.hpp"
#include "core/game_object.hpp"
#include "core/IComponent.hpp"
#include "components/SpriteRenderer.hpp"
#include "renderer/camera.hpp"

struct SDL_Window;
struct SDL_GLContextState;

namespace gep
{
	class [[nodiscard]] game
	{
	public:
		[[nodiscard]]
		auto init() noexcept -> bool;
		auto run() -> void;
		auto shutdown() noexcept -> void;

		inline static TTF_Font* textFont = nullptr;

	private:
		SDL_Window* window_handle;
		SDL_GLContextState* gl_context;
	};
}