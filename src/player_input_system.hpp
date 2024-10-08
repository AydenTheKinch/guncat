#pragma once

#include "components.hpp" // For Motion, etc.

class PlayerInputSystem
{
public:
	PlayerInputSystem();

	void processInput(Motion& motion, int key, int action, GLFWwindow *window);
	bool isOnGround = false;

private:
	GLFWwindow *window;
};
