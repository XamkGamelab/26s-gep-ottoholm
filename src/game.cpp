#include <glad/gl.h>
#include "game.hpp"

#include <cmath>
#include <string>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_mouse.h>

#include <SDL3_image/SDL_image.h>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

#include "core/transform.hpp"
#include "core/gameObject.hpp"
#include "core/scene.hpp"
#include "core/resourceManager.hpp"
#include "input/input_system.hpp"
#include "time/time_manager.hpp"
#include "renderer/camera.hpp"
#include "renderer/renderer_2d.hpp"
#include "renderer/spriteRenderer.hpp"
#include "renderer/texture.hpp"

auto gep::game::init() noexcept -> bool
{
	if(!SDL_Init(SDL_INIT_VIDEO))
	{
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, 
			"SDL_Init failed: %s", SDL_GetError());
		return false;
	}

	// configure SDL to request OpenGL 4.6
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

	// Kaikkien jutuskojen tarkistus, jotta ei oo null, muuten erroria naamariin
	window_handle = SDL_CreateWindow("Gep", 1280, 720, SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL);
	if (window_handle == nullptr)
	{
		SDL_LogError(SDL_LOG_CATEGORY_VIDEO,
			"SDL_CreateWindow: %s", SDL_GetError());
		return false;
	}

	gl_context = SDL_GL_CreateContext(window_handle);
	auto version = gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress);
	if (version == 0)
	{
		SDL_LogError(SDL_LOG_CATEGORY_SYSTEM,
			"SDL_GL_CreateContext failed: %s", SDL_GetError());
		return false;
	}

	int32_t major, minor, profile;
	SDL_GL_GetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, &major);
	SDL_GL_GetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, &minor);
	SDL_GL_GetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, &profile);

	SDL_Log("OpenGL version: %i.%i - Profile: %i", major, minor, profile);
	SDL_Log("GLAD version: %i.%i", GLAD_VERSION_MAJOR(version), GLAD_VERSION_MINOR(version));

	glEnable(GL_BLEND);
	glClearColor(58 / 255.f, 51 / 255.f, 51 / 255.f, 1.0f);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	return true;
}
auto gep::game::run() -> void
{
	int32_t window_width;
	int32_t window_height;
	SDL_GetWindowSize(window_handle, &window_width, &window_height);

	auto& input_system = input::input_system::instance();
	auto& time_manager = time::time_manager::instance();
	auto& resource_manager = core::ResourceManager::instance();

	renderer::renderer_2d renderer{};
	core::Scene scene{ window_width, window_height, 5.0f };
	auto& camera = scene.get_camera();
	const auto face_path = "assets/awesomeface.png";
	auto speed = 5.0f;


	core::GameObject* moving_object = scene.add_game_object();   // up and down
	moving_object->get_transform().set_position(glm::vec3{ -5.0f, 0.0f, 0.0f });
	moving_object->get_transform().set_scale(glm::vec3{ 2.0f });
	auto* moving_sprite = moving_object->add_component<renderer::SpriteRenderer>();
	moving_sprite->set_texture(resource_manager.load_texture(face_path));

	core::GameObject* rotating_object = scene.add_game_object(); // rotates
	rotating_object->get_transform().set_scale(glm::vec3{ 3.0f });
	auto* rotating_sprite = rotating_object->add_component<renderer::SpriteRenderer>();
	rotating_sprite->set_texture(resource_manager.load_texture(face_path));

	core::GameObject* pulsing_object = scene.add_game_object();  // size changes
	pulsing_object->get_transform().set_position(glm::vec3{ 5.0f, 0.0f, 0.0f });
	pulsing_object->get_transform().set_rotation(15.0f);
	pulsing_object->get_transform().set_scale(glm::vec3{ 2.0f });
	auto* pulsing_sprite = pulsing_object->add_component<renderer::SpriteRenderer>();
	pulsing_sprite->set_texture(resource_manager.load_texture(face_path));

	core::GameObject* color_object = scene.add_game_object();    // untextured rectangle
	color_object->get_transform().set_position(glm::vec3{ 0.0f, -3.0f, 0.0f });
	auto* color_sprite = color_object->add_component<renderer::SpriteRenderer>();
	color_sprite->set_size(glm::vec2{ 1.0f, 1.0f });
	color_sprite->set_color(glm::vec4{ 0.0f, 0.0f, 1.0f, 1.0f });

	float elapsed_time = 0.0f;

	bool is_running = true;
	while (is_running)
	{
		time_manager.tick();
		const float delta_time = time_manager.get_delta_time();
		elapsed_time += delta_time;

		input_system.update();

		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
			{
				is_running = false;
				return;
			}

			if (event.type == SDL_EVENT_WINDOW_RESIZED)
			{
				SDL_GetWindowSize(window_handle, &window_width, &window_height);
				SDL_Log("Window resized: %i %i", window_width, window_height);
			}

			// Keeps camera and viewport in sync with screen size. So it wont go over the screen
			renderer.set_viewport(window_width, window_height);
			camera.set_viewport_size(window_width, window_height);

			input_system.process_input(event);
		}
		
		// wasd
		glm::vec3 camera_direction{ 0.0f };
		if (input_system.is_key_pressed(SDLK_W))
		{
			camera_direction.y += 1.0f;
		}
		if (input_system.is_key_pressed(SDLK_S))
		{
			camera_direction.y -= 1.0f;
		}
		if (input_system.is_key_pressed(SDLK_A))
		{
			camera_direction.x -= 1.0f;
		}
		if (input_system.is_key_pressed(SDLK_D))
		{
			camera_direction.x += 1.0f;
		}

		if (glm::length(camera_direction) > 0.0f)
		{
			camera.translate(glm::normalize(camera_direction) * speed * delta_time);
		}

		// Change pos, rotation and scale every frame
		moving_object->get_transform().set_position(glm::vec3{ -5.0f, std::sin(elapsed_time * 2.0f) * 2.0f, 0.0f });
		rotating_object->get_transform().rotate(90.0f * delta_time);
		pulsing_object->get_transform().set_scale(glm::vec3{ 2.0f + std::sin(elapsed_time * 3.0f) * 0.5f });

		// Scene updates and rederers
		scene.update(delta_time);
		renderer.clear();
		scene.render(renderer);

		SDL_GL_SwapWindow(window_handle);
	}
}

auto gep::game::shutdown() noexcept -> void
{
	core::ResourceManager::instance().clear();

	if (gl_context != nullptr)
	{
		SDL_GL_DestroyContext(gl_context);
	}

	if (window_handle != nullptr)
	{
		SDL_DestroyWindow(window_handle);
	}

	SDL_Quit();
}