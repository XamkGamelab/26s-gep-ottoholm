#include "gameObject.hpp"

namespace gep::core
{
	// Updates all components of a gameObject
	auto GameObject::update(float delta_time) -> void
	{
		for (const auto& component : components)
		{
			component->update(delta_time);
		}
	}
}