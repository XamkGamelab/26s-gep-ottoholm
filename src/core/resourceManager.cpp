#include "resourceManager.hpp"
#include <SDL3/SDL_log.h>

namespace gep::core
{
	auto ResourceManager::load_texture(std::string_view texture_path) -> const renderer::texture*
	{
		const std::string key{ texture_path };

		// if loaded use existing
		auto found = textures.find(key);
		if (found != textures.end())
		{
			return found->second.get();
		}

		auto new_texture = std::make_unique<renderer::texture>(texture_path);

		// Error if not found
		if (new_texture->get_id() == 0)
		{
			SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
				"ResourceManager: texture ""%s"" could not be loaded", key.c_str());
			return nullptr;
		}

		// Store it to the textures map
		const renderer::texture* texture_ptr = new_texture.get();
		textures.emplace(key, std::move(new_texture));
		return texture_ptr;
	}

	auto ResourceManager::load_shader(std::string_view shader_name, std::string_view vertex_path, std::string_view fragment_path) -> const renderer::shader*
	{
		const std::string key{ shader_name };

		// if loaded use existing
		auto found = shaders.find(key);
		if (found != shaders.end())
		{
			return found->second.get();
		}

		auto new_shader = std::make_unique<renderer::shader>(vertex_path, fragment_path);

		// Error if not found
		if (new_shader->get_id() == 0)
		{
			SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,
				"ResourceManager: shader ""%s"" could not be loaded", key.c_str());
			return nullptr;
		}

		// Store it to the shaders map
		const renderer::shader* shader_ptr = new_shader.get();
		shaders.emplace(key, std::move(new_shader));
		return shader_ptr;
	}

	auto ResourceManager::get_texture(std::string_view texture_path) const -> const renderer::texture*
	{
		auto found = textures.find(std::string{ texture_path });
		if (found == textures.end())
		{
			return nullptr;
		}

		return found->second.get();
	}

	auto ResourceManager::get_shader(std::string_view shader_name) const -> const renderer::shader*
	{
		auto found = shaders.find(std::string{ shader_name });
		if (found == shaders.end())
		{
			return nullptr;
		}

		return found->second.get();
	}

	// Clean
	auto ResourceManager::clear() noexcept -> void
	{
		textures.clear();
		shaders.clear();
	}
}