#pragma once
#include "shader.hpp"
#include "texture.hpp"
#include "camera.hpp"
#include "../core/transform.hpp"
#include "../Core/ResourceManager.hpp"

namespace gep::renderer
{
	class [[nodiscard]] renderer_2d
	{
	public:
		renderer_2d();
		~renderer_2d();
		static auto instance() -> renderer_2d&
		{
			static renderer_2d static_instance;
			return static_instance;
		}

		auto clear() const noexcept -> void;
		auto draw_quad(const renderer::camera* view_camera,const texture* texture, const core::transform& transform, const glm::vec4& color,
			const glm::vec2& size) const -> void;

		renderer_2d(const renderer_2d&) = delete;
		renderer_2d(renderer_2d&&) = delete;
		renderer_2d operator=(const renderer_2d&) = delete;
		renderer_2d operator=(renderer_2d&&) = delete;

	private:
		uint32_t vao{ 0 }, vbo{ 0 }, ebo{ 0 };
		shader* shader_program;
		auto init_quad() -> void;
	};
}