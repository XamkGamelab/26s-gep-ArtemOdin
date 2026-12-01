#include "ResourceManager.hpp"
#include <SDL3/SDL_log.h>
#include <exception>
#include "../renderer/texture.hpp"
#include <glad/gl.h>
#include <SDL3_image/SDL_image.h>

namespace gep::core
{
     auto ResourceManager::load_texture(const char* t_path) noexcept -> renderer::texture*
    {
        auto find = textures.find(t_path);

        if (find != textures.end())
        {
            return find->second.get();
        }

		std::unique_ptr<renderer::texture> newTexture = std::make_unique<renderer::texture>(t_path);

		if (newTexture->get_id() == 0)
		{
			SDL_LogError(SDL_LOG_CATEGORY_GPU,
				"Texture did not create itself properly at %s", t_path);

			return nullptr;
		}

		renderer::texture* texturePtr = newTexture.get();
		textures.emplace(t_path, std::move(newTexture));

		return texturePtr;
    }

	auto ResourceManager::load_shader(std::string_view v_path, std::string_view f_path) noexcept -> renderer::shader*
	{
		std::pair<std::string, std::string> key(v_path, f_path);
		auto find = shaders.find(key);

		if (find != shaders.end())
		{
			return find->second.get();
		}

		std::unique_ptr<renderer::shader> newShader = std::make_unique<renderer::shader>(v_path, f_path);

		if (newShader->get_id() == 0)
		{
			SDL_LogError(SDL_LOG_CATEGORY_GPU,
				"Shader did not create itself properly at %s, %s", v_path, f_path);
			return nullptr;
		}

		renderer::shader* shaderPtr = newShader.get();
		shaders.emplace(key, std::move(newShader));

		return shaderPtr;
	}
}