
#define GL3W_IMPLEMENTATION
#include <gl3w.h>

// stlib
#include <chrono>

// internal
#include "engine/tiny_ecs_registry.hpp"
#include "engine/cleanup_system.hpp"

#include "physics/physics_system.hpp"
#include "renderer/render_system.hpp"
#include "world/world_system.hpp"
#include "physics/gravity_system.hpp"
#include "camera/camera_system.hpp"
#include "ai/ai_system.hpp"
#include "weapons/weapon_system.hpp"
#include "physics/friction_system.hpp"
#include "menu/menu_system.hpp"
#include "renderer/particle_system.hpp"

#include <LDtkLoader/Project.hpp>

#include "loader/LoaderSystem.hpp"
#include "player/invincibility_system.hpp"


using Clock = std::chrono::high_resolution_clock;

constexpr float MAX_TICK_MS =  16.f; // ~60 FPS

float fps_timer = 0.0f;
float fps = 0.0f;
bool esc_key_pressed = false;

// Entry point
int main()
{
	// Global systems
	WorldSystem world;
	RenderSystem renderer;
	// MenuSystem menuSystem;
	GravitySystem gravity;
	PhysicsSystem physics;
	CameraSystem cameras;
	AISystem ai;
	CleanupSystem cleanup;
	PlayerInputSystem playerinput;
	ParticleSystem particles;

	float buffered_elapsed_ms = 0;
	const float slower_update_tick_ms = 1000.f;

	float elapsed_ms_capper = 0;

	// Initializing window
	GLFWwindow *window = world.create_window();
	if (!window)
	{
		// Time to read the error message
		printf("Press any key to exit");
		getchar();
		return EXIT_FAILURE;
	}

	cameras.createCamera();

	// Initialize the main systems
	renderer.init(window);
	world.init(&renderer);
	renderer.fontInit();

	// Variable timestep loop
	auto t = Clock::now();
	while (!world.is_over())
	{
		// Process system messages to keep the window responsive
		glfwPollEvents();

		world.updateMusic();

		// Calculate elapsed times in milliseconds
		auto now = Clock::now();
		float elapsed_ms = (float)(std::chrono::duration_cast<std::chrono::microseconds>(now - t)).count() / 1000;
		t = now;

		fps_timer += elapsed_ms;

		if (fps_timer >= 1000.0f)
		{
			fps = fmin(1000/elapsed_ms, 60.f);
			fps_timer = 0.0f;
			// std::cout << "FPS: " << fps << std::endl;
		}

		const bool tick_too_long = elapsed_ms > MAX_TICK_MS;

		elapsed_ms = static_cast<float>(tick_too_long) * MAX_TICK_MS + static_cast<float>(!tick_too_long) * elapsed_ms;

		// Render the menu first before starting the game steps
		menuSystem.step(elapsed_ms,window, world, renderer);

		if(elapsed_ms_capper < MAX_TICK_MS)
		{
			elapsed_ms_capper += elapsed_ms;
			continue;
		}

		elapsed_ms = elapsed_ms_capper;
		elapsed_ms_capper = 0;

		if (menuSystem.getCurrentState() == GAME_STATE::MAIN_MENU || menuSystem.getCurrentState() == GAME_STATE::PAUSED)
		{
			renderer.draw(menuSystem.getCurrentState(), 0, world);
			continue;
		}
		// Only update game systems when in GAMEPLAY state
		if (menuSystem.getCurrentState() == GAME_STATE::GAMEPLAY)
		{
			world.step(elapsed_ms);
			gravity.step(elapsed_ms);
			particles.step(elapsed_ms);
			playerinput.step(elapsed_ms);
			ai.step(elapsed_ms);
			cameras.step(elapsed_ms);
			physics.step(elapsed_ms);
			friction_system.step(elapsed_ms);
			weapon_system.step(elapsed_ms, world);
			weapon_system.updateWeaponPosition(weapon_system.get_equipped_weapon(), registry.players.entities[0]);
			world.handle_collisions();
			invincibility_system.step(elapsed_ms);

			// Cleanup
			buffered_elapsed_ms += elapsed_ms;
			if (buffered_elapsed_ms >= slower_update_tick_ms)
			{
				cleanup.cleanup();
				buffered_elapsed_ms = 0;
			}
		}
		if (menuSystem.getCurrentState() == GAME_STATE::THE_END)
		{
			menuSystem.step(elapsed_ms, window, world, renderer);
			renderer.draw(menuSystem.getCurrentState(), elapsed_ms, world);
			//loader.set_lore_found(0);
			//loader.set_lore_found(1);
			//loader.set_lore_found(2);
			loader.set_outfit_found(0);
			loader.set_outfit_found(1);
			loader.set_outfit_found(2);
			loader.set_outfit_found(3);
		}

		// Note, render now takes the elapsed time for animation purposes
		renderer.draw(menuSystem.getCurrentState(), elapsed_ms, world);

		buffered_elapsed_ms = 0;
	}

	return EXIT_SUCCESS;
}
