#include "Scene.hpp"

namespace gep::core
{
	auto Scene::Update(float deltaTime) noexcept -> void
	{
		const size_t count = gameobjects.size();

		for (size_t i = 0; i < count; ++i)
		{
			game_object* gameObject = gameobjects[i].get();

			if (gameObject && !gameObject->toRemove)
			{
				gameObject->Update(deltaTime);
			}
		}

		std::erase_if(gameobjects, [](const auto& gameObject)
			{
				return !gameObject || gameObject->toRemove;
			});
	}

	auto Scene::Draw(float deltaTime) noexcept -> void
	{
		for (const auto& gameObject : gameobjects)
		{
			gameObject->Draw(scene_camera.get(), deltaTime);
		}
	}

	auto Scene::create_gameobject(std::string objectname, glm::vec3 position, glm::quat rotation, glm::vec3 scale) 
		noexcept ->game_object*
	{
		std::unique_ptr<game_object> gameObject = std::make_unique<game_object>(objectname, position, rotation, scale);

		game_object* pointer = gameObject.get();

		gameobjects.push_back(std::move(gameObject));

		return pointer;
	}

	auto Scene::get_gameobject(std::string objectname) noexcept -> game_object*
	{
		for (const auto& gameObject : gameobjects)
		{
			if (gameObject->get_name() == objectname)
				return gameObject.get();
		}
		return nullptr;
	}

	auto Scene::remove_gameobject(std::string objectname) noexcept -> void
	{
		auto start = gameobjects.begin();
		auto end = gameobjects.end();

		for (auto i = start; i != end; i++)
		{
			game_object* gameObject = i->get();

			if (gameObject->get_name() == objectname) 
			{
				gameObject->toRemove = true;
				break;
			}
		}

	}

	auto Scene::remove_gameobject(game_object* gameobject) noexcept -> void
	{
		auto start = gameobjects.begin();
		auto end = gameobjects.end();
		for (auto i = start; i != end; i++)
		{
			game_object* gameObject = i->get();
			if (gameObject == gameobject) 
			{
				gameObject->toRemove = true;
				break;
			}
		}
	}


	Scene::~Scene()
	{
		gameobjects.clear();
	}
}