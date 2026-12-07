#pragma once
#include <cstdint>
#include <memory>
#include <vector>
#include "gameObject.hpp"
#include "renderer/camera.hpp"

namespace gep::renderer
{
	class renderer_2d;
}

namespace gep::core
{
	class [[nodiscard]] Scene
	{
	public:
		Scene(int32_t viewport_width, int32_t viewport_height, float camera_size = 5.0f);

		// Add, Remove, Get gameObjects
		auto add_game_object() -> GameObject*;
		auto remove_game_object(const GameObject* game_object) -> bool;
		auto get_game_objects() const noexcept -> const std::vector<std::unique_ptr<GameObject>>& { return game_objects; }

		auto get_camera() noexcept -> renderer::camera& { return scene_camera; }

		auto update(float delta_time) -> void;

		auto render(const renderer::renderer_2d& renderer) const -> void;

	private:
		std::vector<std::unique_ptr<GameObject>> game_objects;
		renderer::camera scene_camera;
	};
}