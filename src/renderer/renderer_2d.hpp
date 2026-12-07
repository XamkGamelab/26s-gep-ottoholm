#pragma once
#include <cstdint>
#include "shader.hpp"
#include "texture.hpp"

namespace gep::core
{
	class transform;
}

namespace gep::renderer
{
	class camera;

	class [[nodiscard]] renderer_2d
	{
	public:
		renderer_2d();
		~renderer_2d();

		auto clear() const noexcept -> void;
		auto set_viewport(int32_t width, int32_t height) const noexcept -> void;
		auto draw_quad(const core::transform& transform, const texture& tex, const camera& camera, const glm::vec4& color) const -> void;

		// White texture for sprites with no texture
		auto get_white_texture() const noexcept -> const texture& { return white_texture; }

		renderer_2d(const renderer_2d&) = delete;
		renderer_2d(renderer_2d&&) = delete;
		renderer_2d operator=(const renderer_2d&) = delete;
		renderer_2d operator=(renderer_2d&&) = delete;

	private:
		uint32_t vao{ 0 }, vbo{ 0 }, ebo{ 0 };
		const shader* shader_program{ nullptr };
		texture white_texture;

		auto init_quad() -> void;
	};
}