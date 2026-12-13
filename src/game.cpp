#include "game.hpp"

auto gep::game::init() noexcept -> bool
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
			"SDL_Init failed: %s", SDL_GetError());
		return false;
	}

	if (!TTF_Init())
	{
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
			"TTF_Init failed: %s", SDL_GetError());
		return false;
	}

	textFont = TTF_OpenFont("assets/fonts/TD_Font.ttf", 80.0f);

	if (textFont == nullptr)
	{
		SDL_Log("Font could not open");
		return false;
	}

	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

	window_handle = SDL_CreateWindow("Tower Defence", 1280, 720, SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL);

	const float aspectRatio = 16.0f / 9.0f;

	SDL_SetWindowAspectRatio(window_handle, aspectRatio, aspectRatio);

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

	float aspectRatio =  720.0f / 1280.0f;

	auto& renderer = renderer::renderer_2d::instance();
	auto& input_system = input::input_system::instance();
	auto& time_system = time::time_system::instance();
	auto& resource_manager = core::ResourceManager::instance();
	auto& scene = core::Scene::instance();
	auto& enemy_manager = towerdefence::EnemyManager::instance();
	auto& tower_manager = towerdefence::TowerManager::instance();
	auto& game_manager = towerdefence::GameManager::instance();

	bool is_running = true;

	glm::vec3 cam_position{ 0.0f, 0.0f, 10.0f };

	renderer::camera* main_camera = scene.create_camera((float)window_width, (float)window_height, 5.0f);

	main_camera->set_position(cam_position);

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

			if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED)
			{
				glViewport(0, 0, event.window.data1, event.window.data2);
				main_camera->set_size(window_width, window_height, 5.0f);
			}

			input_system.process_input(event);
		}

		renderer.clear();
		enemy_manager.instance().Update(time_system.GetDeltaTime());
		scene.Update(time_system.GetDeltaTime());
		scene.Draw(time_system.GetDeltaTime());


		if (input_system.is_key_down(SDLK_1)) 
			game_manager.NumberPressed(1);

		if (input_system.is_key_down(SDLK_2))
			game_manager.NumberPressed(2);

		if (input_system.is_key_down(SDLK_3))
			game_manager.NumberPressed(3);

		if (input_system.is_key_down(SDLK_4))
			game_manager.NumberPressed(4);

		if (input_system.is_key_down(SDLK_5))
			game_manager.NumberPressed(5);

		if (input_system.is_key_down(SDLK_6))
			game_manager.NumberPressed(6);

		if (input_system.is_key_down(SDLK_7))
			game_manager.NumberPressed(7);

		if (input_system.is_key_down(SDLK_8))
			game_manager.NumberPressed(8);

		if (input_system.is_key_down(SDLK_9))
			game_manager.NumberPressed(9);

		if (input_system.is_key_down(SDLK_0))
			game_manager.NumberPressed(10);



		if (input_system.is_key_down(SDLK_U))
			game_manager.BeginUpgrade();

		if (input_system.is_key_down(SDLK_ESCAPE))
			game_manager.CancelAction();

		if (input_system.is_key_down(SDLK_RETURN))
			game_manager.ConfirmAction();

		if (input_system.is_key_down(SDLK_SPACE))
			game_manager.ContinueGame();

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

	if(textFont != nullptr)
	{
		TTF_CloseFont(textFont);
	}

	TTF_Quit();

	SDL_Quit();
}