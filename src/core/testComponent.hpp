#pragma once
#include <cstdint>
#include <SDL3/SDL_log.h>
#include "IComponent.hpp"

namespace gep::core
{
	class TestComponent1 : public IComponent
	{
	public:
		using IComponent::IComponent;

		auto update(float delta_time) -> void override
		{
			elapsed_time += delta_time;
			if (elapsed_time >= 2.0f)
			{
				elapsed_time -= 2.0f;
				SDL_Log("UPDATE TEST 1!#¤ ");
			}
		}

	private:
		float elapsed_time = 1.0f;
	};

	class TestComponent2 : public IComponent
	{
	public:
		using IComponent::IComponent;

		auto update(float delta_time) -> void override
		{
			elapsed_time += delta_time;
			if (elapsed_time >= 2.0f)
			{
				elapsed_time -= 2.0f;
				SDL_Log("UPDATE TEST 2!#¤ ");
			}
		}

	private:
		float elapsed_time = 0.0f;
	};
}