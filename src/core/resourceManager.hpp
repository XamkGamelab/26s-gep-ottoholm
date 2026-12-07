#pragma once
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include "renderer/shader.hpp"
#include "renderer/texture.hpp"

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
		ResourceManager& operator=(const ResourceManager&) = delete;
		ResourceManager& operator=(ResourceManager&&) = delete;

		// Loads texture and shader, use path and name to identify, return non-owning pointer
		auto load_texture(std::string_view texture_path) -> const renderer::texture*;
		auto load_shader(std::string_view shader_name, std::string_view vertex_path, std::string_view fragment_path) -> const renderer::shader*;

		// Gets terxture and shader that are already loaded in the game
		auto get_texture(std::string_view texture_path) const -> const renderer::texture*;
		auto get_shader(std::string_view shader_name) const -> const renderer::shader*;

		// Clean everything
		auto clear() noexcept -> void;

	private:
		ResourceManager() = default;
		~ResourceManager() = default;

		std::unordered_map<std::string, std::unique_ptr<renderer::texture>> textures;
		std::unordered_map<std::string, std::unique_ptr<renderer::shader>> shaders;
	};
}