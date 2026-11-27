#include "transform.hpp"
#include <SDL3/SDL_log.h>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/quaternion.hpp>

namespace gep::core::component
{
	transform::transform(game_object* gameobject, glm::vec3 pos, glm::quat rot, glm::vec3 scal) : IComponent(gameobject)
	{
		position = pos;
		rotation = rot;
		scale = scal;
	}


	transform::~transform()
	{

	}

	auto transform::get_model_matrix() const noexcept -> glm::mat4
	{
		glm::mat4 translation_matrix = glm::translate(glm::mat4(1.0f), position);

		glm::mat4 rotation_matrix = glm::toMat4(rotation);

		glm::mat4 scale_matrix = glm::scale(glm::mat4(1.0f), scale);

		return translation_matrix * rotation_matrix * scale_matrix;
	}

	auto transform::set_position(const glm::vec3& value) noexcept -> void
	{
		position = value;
	}

	auto transform::set_rotation(const glm::quat& value) noexcept -> void
	{
		rotation = value;
	}

	auto transform::set_scale(const glm::vec3& value) noexcept -> void
	{
		scale = value;
	}


	auto transform::get_position() const noexcept -> glm::vec3
	{
		return position;
	}
	
	auto transform::get_rotation() const noexcept -> glm::quat
	{
		return rotation;
	}

	auto transform::get_scale() const noexcept -> glm::vec3
	{
		return scale;
	}

	auto transform::Update(float deltaTime) noexcept -> void
	{
		SDL_Log("Updating Transform of %s", owner->get_object_name().c_str());
	}
}