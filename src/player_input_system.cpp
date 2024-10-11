// PlayerInput.cpp
//#include <GLFW/glfw3.h>
#include "player_input_system.hpp"
#include "tiny_ecs_registry.hpp"

PlayerInputSystem::PlayerInputSystem()
{
	// stub
}

void PlayerInputSystem::processInput(Motion& motion, int key, int action, GLFWwindow *window)
{
	int space_key = glfwGetKey(window, GLFW_KEY_SPACE);
	int a_key = glfwGetKey(window, GLFW_KEY_A);
	int d_key = glfwGetKey(window, GLFW_KEY_D);

	float movement_speed = 100.f;
	float jump_speed = 400.02f;

	// Reset velocity
	motion.velocity.x = 0;

	// Move left
	if (a_key == GLFW_PRESS)
	{
		motion.velocity.x -= movement_speed;
	}

	// Move right
	if (d_key == GLFW_PRESS)
	{
		motion.velocity.x += movement_speed;
	}

	// Jump
	if (space_key == GLFW_PRESS && isOnGround == true)
	{
		motion.velocity.y -= jump_speed;
		isOnGround = false;
	}
}
