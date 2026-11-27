#pragma once

namespace gep::core
{
	class GameObject;

	class IComponent
	{
	public:

		// Konstructor with the owning GameObject pointer
		IComponent(GameObject* owner_object) noexcept: owner{ owner_object } {}

		// Default destruktor
		virtual ~IComponent() = default;


		[[nodiscard]]
		auto get_owner() const noexcept -> GameObject* { return owner; }

		// Update method
		virtual auto update([[maybe_unused]] float delta_time) -> void {}

	private:
		GameObject* owner;
	};
}