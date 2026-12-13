#pragma once
#include <string_view>
#include <cstdint>
#include <SDL3_image/SDL_image.h>

namespace gep::renderer
{
	class [[nodiscard]] texture
	{
	public:
		texture() = default;
		~texture();
		texture(const char* t_path);
		texture(SDL_Surface* surface);

		auto get_id() const noexcept -> uint32_t { return id; }
		auto bind(uint16_t unit) const noexcept -> void;

		texture(const texture&) = delete;
		texture& operator=(const texture&) = delete;

		texture(texture&& rhs) noexcept;
		texture& operator=(texture&& rhs) noexcept;
	

	private:
		uint32_t id{ 0 };
		uint32_t width { 0 };
		uint32_t height { 0 };

		auto init(SDL_Surface* surface, bool isText) noexcept -> void;
		auto clear() -> void;

	};
}