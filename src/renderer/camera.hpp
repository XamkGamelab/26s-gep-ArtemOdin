#pragma once
#include <glm/glm.hpp>
#include <glm/fwd.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace gep::renderer
{
	class [[nodiscard]] camera
	{
	public:
		//get_projection_matrix
		//get_view_matrix

		//vec3 get_position
		//transform get_transform

		camera(float width, float height, float size);
		~camera();

		camera(const camera&) = delete;
		camera& operator=(const camera&) = delete;

		auto get_projection_matrix() const noexcept -> glm::mat4;
		auto get_view_matrix() const noexcept -> glm::mat4;

		auto set_position(const glm::vec3& value) noexcept -> void;

		auto get_position() const noexcept -> glm::vec3;

		auto set_size(float width, float height, float size) noexcept -> void;


	private:
		float camera_width;
		float camera_height;
		float camera_size;

		glm::vec3 position{ 0 };
		 // projection_matrix
		//orthographic camera size 5 --> vertical: 10

		//resolve_projection_matrix(w, h, s)
		//top, bottom, left, right 
		// --> width * 0.5f (aspect ratio = w/h)
		// --> height * 0.5f
		//glm::ortho();
		// near, far --> [-1,1]
	};
}