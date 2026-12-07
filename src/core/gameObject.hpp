#pragma once
#include <memory>
#include <vector>
#include "IComponent.hpp"
#include "transform.hpp"

namespace gep::core
{
	class [[nodiscard]] GameObject
	{
	public:
		GameObject() = default;

		// Transform of the gameObject
		auto get_transform() noexcept -> transform& { return object_transform; }

		// Creates T type component and attaches it to this GameObject and returns the non-owning pointer 
		template<typename T>
		auto add_component() -> T*
		{
			auto component = std::make_unique<T>(this);
			T* component_ptr = component.get();
			components.push_back(std::move(component));
			return component_ptr;
		}

		// Returns the first type T component and nullptr if it finds nothign
		template<typename T>
		auto get_component() noexcept -> T*
		{
			for (const auto& component : components)
			{
				if (T* result = dynamic_cast<T*>(component.get()))
				{
					return result;
				}
			}

			return nullptr;
		}

		auto update(float delta_time) -> void;

	private:

		transform object_transform;

		// GameObject can store different types of components
		// if the gameObject is destroyed the components are also destroyed
		std::vector<std::unique_ptr<IComponent>> components;
	};
}