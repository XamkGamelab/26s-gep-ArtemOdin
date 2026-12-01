#pragma once
#include "../renderer/texture.hpp"
#include "../renderer/shader.hpp"
#include <string>
#include <map>

namespace gep::core
{
	class [[nodiscard]] ResourceManager
	{
	public:
		static auto instance() -> ResourceManager&
		{
			static ResourceManager static_instance;
			return static_instance;
		}

		ResourceManager(const ResourceManager&) = delete;
		ResourceManager(ResourceManager&&) = delete;
		ResourceManager operator=(const ResourceManager&) = delete;
		ResourceManager operator=(ResourceManager&&) = delete;

		auto load_texture(const char* t_path) noexcept -> renderer::texture*;
		auto load_shader(std::string_view v_path, std::string_view f_path) noexcept -> renderer::shader*;


	private:
		ResourceManager() = default;
		~ResourceManager() = default;

		std::map<std::string, std::unique_ptr<renderer::texture>> textures;
		std::map<std::pair<std::string, std::string>, std::unique_ptr<renderer::shader>> shaders;
	};
}