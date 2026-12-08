#pragma once
#include <glm/glm.hpp>
#include <glm/fwd.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "IComponent.hpp"

namespace gep::core
{

	class [[nodiscard]] transform
	{
	public:

		transform(glm::vec3 pos, glm::quat rot, glm::vec3 scal);
		~transform();

		transform(const transform&) = delete;
		transform& operator=(const transform&) = delete;

		auto get_model_matrix() const noexcept -> glm::mat4;

		auto set_position(const glm::vec3& value) noexcept -> void;

		auto set_rotation(const glm::quat& value) noexcept -> void;

		auto set_scale(const glm::vec3& value) noexcept -> void;

		auto LookAt(const glm::vec3& target) noexcept -> void;

		auto get_position() const noexcept -> glm::vec3;

		auto get_rotation() const noexcept -> glm::quat;

		auto get_scale() const noexcept -> glm::vec3;

	private:
		glm::vec3 position{ 0 };
		glm::quat rotation{ 1.0f, 0.0f, 0.0f, 0.0f };
		glm::vec3 scale{ 1.0f };

	};
}