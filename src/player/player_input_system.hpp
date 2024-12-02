#pragma once

#include "engine/components.hpp" // For Motion, etc.
#include <SDL.h>
#include <SDL_mixer.h>

class PlayerInputSystem
{
public:
	PlayerInputSystem();

	void processKeyInput(Entity entity, Motion &motion, int key, int action, GLFWwindow *window);
	void processMouseInput(Entity entity, Motion &motion, Weapon &weapon, Crosshair &ch, int key, int action,
						   GLFWwindow *window);
	void step(float elapsed_ms_since_last_update);

	bool fps_toggle = false;

	static void clear_inputs();

private:
	GLFWwindow *window;
	Mix_Chunk *jump_sound;
	Mix_Chunk *weapon_swap_sound;
};
