#include "spriteRenderer.hpp"
#include "renderer_2d.hpp"
#include "texture.hpp"
#include "camera.hpp"
#include "core/gameObject.hpp"
#include "core/transform.hpp"

namespace gep::renderer
{
	auto SpriteRenderer::render(const renderer_2d& renderer, const camera& camera) const -> void
	{
		// Sprite size * transform scale 
		core::transform draw_transform = get_owner()->get_transform();
		draw_transform.set_scale(glm::vec3{ size, 1.0f } *draw_transform.get_scale());

		// Assing texture, if empty just white
		const texture* tex = sprite_texture;
		if (tex == nullptr)
		{
			tex = &renderer.get_white_texture();
		}

		renderer.draw_quad(draw_transform, *tex, camera, color);
	}
}