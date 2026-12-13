#include "camera.hpp"


namespace gep::renderer
{

	camera::camera(float width, float height, float size)
	{
		camera_width = width;
		camera_height = height;
		camera_size = size;

	}

	auto camera::set_size(float width, float height, float size) noexcept -> void
	{
		camera_width = width;
		camera_height = height;
		camera_size = size;
	}

	camera::~camera()
	{

	}

	auto camera::get_projection_matrix() const noexcept -> glm::mat4
	{
		const float aspect = camera_width / camera_height;

		const float half_height = camera_size;
		const float half_width = camera_size * aspect;

		return glm::ortho(-half_width, half_width, -half_height, half_height, -100.0f, 100.0f);
	}

	auto camera::get_view_matrix() const noexcept -> glm::mat4
	{
		return glm::translate(glm::mat4(1.0f), -position);
	}

	auto camera::set_position(const glm::vec3& value) noexcept -> void
	{
		position = value;
	}

	auto camera::get_position() const noexcept -> glm::vec3
	{
		return position;
	}

	
}