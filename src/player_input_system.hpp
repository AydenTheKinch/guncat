#pragma once

#include "components.hpp" // For Motion, etc.

class PlayerInputSystem
{
public:
	PlayerInputSystem();

	void processKeyInput(Motion& motion, int key, int action, GLFWwindow *window);
	void processMouseInput(Motion &motion, Weapon &weapon, Crosshair &ch, int key, int action, GLFWwindow *window);
	bool isOnGround = false;

private:
	GLFWwindow *window;
};
