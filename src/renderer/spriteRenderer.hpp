#pragma once
#include <cstdint>
#include <glm/glm.hpp>
#include "core/IComponent.hpp"

namespace gep::renderer
{
	class texture;
	class camera;
	class renderer_2d;

	class SpriteRenderer : public core::IComponent
	{
	public:
		using core::IComponent::IComponent;

		auto render(const renderer_2d& renderer, const camera& camera) const -> void;

		// set/remove textrue
		auto set_texture(const texture* new_texture) noexcept -> void { sprite_texture = new_texture; }
		auto remove_texture() noexcept -> void { sprite_texture = nullptr; }

		// Color tint
		auto set_color(const glm::vec4& new_color) noexcept -> void { color = new_color; }

		// Size of the sprite
		auto set_size(const glm::vec2& new_size) noexcept -> void { size = new_size; }

		// Layer of the rendering, smallest = bottom & largest = top
		auto set_layer(int32_t new_layer) noexcept -> void { layer = new_layer; }
		auto get_layer() const noexcept -> int32_t { return layer; }

	private:
		const texture* sprite_texture{ nullptr };
		glm::vec4 color{ 1.0f };
		glm::vec2 size{ 1.0f };
		int32_t layer{ 0 };
	};
}