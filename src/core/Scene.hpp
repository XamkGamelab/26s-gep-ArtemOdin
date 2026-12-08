#pragma once
#include "game_object.hpp"
#include "../renderer/camera.hpp"

namespace gep::core
{
	class [[nodiscard]] Scene
	{
	public:
		static auto instance() -> Scene&
		{
			static Scene static_instance;
			return static_instance;
		}

		Scene(const Scene&) = delete;
		Scene(Scene&&) = delete;
		Scene operator=(const Scene&) = delete;
		Scene operator=(Scene&&) = delete;

		auto Update(float deltaTime) noexcept -> void;
		auto Draw(float deltaTime) noexcept -> void;

		auto create_gameobject(std::string objectname, glm::vec3 position, glm::quat rotation, glm::vec3 scale) 
			noexcept -> game_object*;
		auto get_gameobject(std::string objectname) noexcept -> game_object*;
		auto get_gameobjects() const noexcept -> const std::vector<std::unique_ptr<game_object>>* 
		{
			return &gameobjects;
		}
		auto remove_gameobject(std::string objectname) noexcept -> void;
		auto remove_gameobject(game_object* gameobject) noexcept -> void;

		auto create_camera(float width, float height, float size) -> renderer::camera* 
		{
			scene_camera = std::make_unique<renderer::camera>(width, height, size);
			return scene_camera.get();
		}
		auto get_camera() const noexcept -> renderer::camera*
		{
			return scene_camera.get();
		}

	private:
		Scene() = default;
		~Scene();

		std::vector<std::unique_ptr<game_object>> gameobjects;
		std::unique_ptr<renderer::camera> scene_camera;
	};
}