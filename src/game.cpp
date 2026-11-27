#include <glad/gl.h>
#include "game.hpp"

#include <string>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_mouse.h>

#include <SDL3_image/SDL_image.h>

#include <glm/glm.hpp>
#include <glm/fwd.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "input/input_system.hpp"
#include "time/time_system.hpp"

#include "renderer/renderer_2d.hpp"
#include "renderer/texture.hpp"
#include "core/transform.hpp"
#include "core/game_object.hpp"
#include "core/IComponent.hpp"
#include "components/SpriteRenderer.hpp"
#include "renderer/camera.hpp"


auto gep::game::init() noexcept -> bool
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
			"SDL_Init failed: %s", SDL_GetError());
		return false;
	}

	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

	window_handle = SDL_CreateWindow("Gep", 1280, 720, SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL);
	if (window_handle == nullptr)
	{
		SDL_LogError(SDL_LOG_CATEGORY_VIDEO,
			"SDL_CreateWindow failed: %s", SDL_GetError());
		return false;
	}

	gl_context = SDL_GL_CreateContext(window_handle);
	auto version = gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress);
	if (version == 0)
	{
		SDL_LogError(SDL_LOG_CATEGORY_SYSTEM,
			"SDL_GL_CreateContext failed: %s", SDL_GetError());
		return false;
	}

	int32_t major, minor, profile;
	SDL_GL_GetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, &major);
	SDL_GL_GetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, &minor);
	SDL_GL_GetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, &profile);

	SDL_Log("OpenGL version: %i.%i - Profile: %i", major, minor, profile);
	SDL_Log("GLAD version: %i.%i", GLAD_VERSION_MAJOR(version), GLAD_VERSION_MINOR(version));

	glEnable(GL_BLEND);

	glClearColor(58 / 255.f, 51 / 255.f, 51 / 255.f, 1.0f);

	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	return true;
}

auto gep::game::run() -> void
{
	int32_t window_width;
	int32_t window_height;
	SDL_GetWindowSize(window_handle, &window_width, &window_height);

	auto& input_system = input::input_system::instance();
	auto& time_system = gep::time::time_system::instance();


	auto speed = 5.0f;

	bool is_running = true;

	glm::vec3 cam_position{ 1.0f, 1.0f, -10.0f };

	glm::vec3 position1{ 1.0f, 0.0f, 0.0f };
	glm::vec3 position2{ -1.0f, 0.0f, 0.0f };

	glm::quat rotation1{ 1.0f, 0.0f, 0.0f, 0.0f };
	glm::quat rotation2{ 1.0f, 0.0f, 0.0f, 0.0f };

	glm::vec3 scale1 { 1.0f };
	glm::vec3 scale2 { 3.0f };

	core::game_object go1("GameObject1");
	go1.add_component<core::component::transform>(position1, rotation1, scale1);
	core::component::transform* transform_1 = go1.get_component<core::component::transform>();

	core::game_object go2("GameObject2");
	go2.add_component<core::component::transform>(position2, rotation2, scale2);
	core::component::transform* transform_2 = go2.get_component<core::component::transform>();

	renderer::camera main_camera{(float)window_width, (float)window_height, 3.0f};

	main_camera.set_position(cam_position);

	renderer::renderer_2d renderer{ main_camera };

	glm::vec3 x_axis{ 1.0f, 0.0f, 0.0f };
	glm::vec3 y_axis{ 0.0f, 1.0f, 0.0f };
	glm::vec3 z_axis{ 0.0f, 0.0f, 1.0f };


	renderer::texture texture1{"assets/textures/awesomeface.png"};
	go1.add_component<core::component::SpriteRenderer>();
	go2.add_component<core::component::SpriteRenderer>();

	while (is_running)
	{
		input_system.update();
		time_system.Tick();

		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
			{
				is_running = false;
				return;
			}

			if (event.type == SDL_EVENT_WINDOW_RESIZED)
			{
				SDL_GetWindowSize(window_handle, &window_width, &window_height);
				SDL_Log("Window resized: %i %i", window_width, window_height);
			}

			input_system.process_input(event);
		}

		renderer.clear();

		rotation1 = transform_1->get_rotation();

		float delta = 100 * time_system.GetDeltaTime();

		glm::quat delta_rotation = glm::angleAxis(glm::radians(delta), z_axis);

		rotation1 *= delta_rotation;

		transform_1->set_rotation(rotation1);

		transform_1->Update(time_system.GetDeltaTime());


		rotation2 = transform_2->get_rotation();

		delta_rotation = glm::angleAxis(glm::radians(delta), x_axis);

		rotation2 *= delta_rotation;

		transform_2->set_rotation(rotation2);

		transform_2->Update(time_system.GetDeltaTime());

		renderer.draw_quad(texture1, *transform_1);
		renderer.draw_quad(texture1, *transform_2);

		go1.get_component<core::component::SpriteRenderer>()->Update(time_system.GetDeltaTime());
		go2.get_component<core::component::SpriteRenderer>()->Update(time_system.GetDeltaTime());

		SDL_GL_SwapWindow(window_handle);
	}
}

auto gep::game::shutdown() noexcept -> void
{
	if (gl_context != nullptr)
	{
		SDL_GL_DestroyContext(gl_context);
	}

	if (window_handle != nullptr)
	{
		SDL_DestroyWindow(window_handle);
	}

	SDL_Quit();
}