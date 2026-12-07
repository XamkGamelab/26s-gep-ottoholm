#include "scene.hpp"
#include <algorithm>
#include <vector>
#include "renderer/spriteRenderer.hpp"

namespace gep::core
{
	Scene::Scene(int32_t viewport_width, int32_t viewport_height, float camera_size): scene_camera(viewport_width, viewport_height, camera_size) {}

	// Create and new gameObject to scene
	auto Scene::add_game_object() -> GameObject*
	{
		auto game_object = std::make_unique<GameObject>();
		GameObject* game_object_ptr = game_object.get();
		game_objects.push_back(std::move(game_object));
		return game_object_ptr;
	}

	// Delete gameObject from scene
	auto Scene::remove_game_object(const GameObject* game_object) -> bool
	{
		const auto removed_count = std::erase_if(game_objects,
			[game_object](const std::unique_ptr<GameObject>& owned) { return owned.get() == game_object; });

		return removed_count > 0;
	}

	// Update all gameObjects in scene
	auto Scene::update(float delta_time) -> void
	{
		for (const auto& game_object : game_objects)
		{
			game_object->update(delta_time);
		}
	}

	auto Scene::render(const renderer::renderer_2d& renderer) const -> void
	{
		// Get sprites for all gameObjects
		std::vector<const renderer::SpriteRenderer*> sprites;
		for (const auto& game_object : game_objects)
		{
			const renderer::SpriteRenderer* sprite = game_object->get_component<renderer::SpriteRenderer>();
			if (sprite != nullptr)
			{
				sprites.push_back(sprite);
			}
		}

		// Sort sprite layers
		std::stable_sort(sprites.begin(), sprites.end(),
			[](const renderer::SpriteRenderer* a, const renderer::SpriteRenderer* b) { return a->get_layer() < b->get_layer(); });

		for (const renderer::SpriteRenderer* sprite : sprites)
		{
			sprite->render(renderer, scene_camera);
		}
	}
}