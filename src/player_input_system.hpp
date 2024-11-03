#pragma once

#include "components.hpp" // For Motion, etc.

class PlayerInputSystem
{
public:
	PlayerInputSystem();

	void processKeyInput(Entity entity, Motion &motion, int key, int action, GLFWwindow *window);
	void processMouseInput(Entity entity, Motion &motion, Weapon &weapon, Crosshair &ch, int key, int action,
						   GLFWwindow *window);
	void step(float elapsed_ms_since_last_update);

private:
	GLFWwindow *window;
};
