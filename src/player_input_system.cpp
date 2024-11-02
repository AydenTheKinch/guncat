// PlayerInput.cpp
//#include <GLFW/glfw3.h>
#include "player_input_system.hpp"
#include "tiny_ecs_registry.hpp"
#include "weapon_system.hpp"

PlayerInputSystem::PlayerInputSystem()
{
	// stub
}
// modified to take another entity so that we can get player animation.
void PlayerInputSystem::processKeyInput(Entity entity, Motion &motion, int key, int action, GLFWwindow *window)
{
	static bool a_key_was_pressed = false;
	static bool d_key_was_pressed = false;

	int space_key = glfwGetKey(window, GLFW_KEY_SPACE);
	int a_key = glfwGetKey(window, GLFW_KEY_A);
	int d_key = glfwGetKey(window, GLFW_KEY_D);

	float movement_speed = 200.f;
	float jump_speed = 400.02f;
	float momentum_boost = 50.f; 
	float momentum_slow = 100.f; 
	float max_velocity = 300.f; 
	float friction = 0.98f; 

	
	bool isUnderMomentum = fabs(motion.velocity.x) > movement_speed;

	if (registry.players.has(entity))
	{
		Player &player = registry.players.get(entity);
		Animation &animation = registry.animations.get(entity);

		// Movement to the left
		if (a_key == GLFW_PRESS && d_key == GLFW_RELEASE)
		{
			if (isUnderMomentum && motion.velocity.x < 0)
			{
				// Add momentum boost if moving left due to a shot
				motion.velocity.x -= momentum_boost;
			}
			else if (isUnderMomentum && motion.velocity.x > 0)
			{
				// Counter-strafe to slow down momentum to the right
				motion.velocity.x -= momentum_slow;
			}
			else
			{
				// Regular left movement
				motion.velocity.x = -movement_speed;
			}

			// Clamp to maximum velocity
			if (motion.velocity.x < -max_velocity)
			{
				motion.velocity.x = -max_velocity;
			}

			a_key_was_pressed = true;
			animation.type = WALK;
		}
		else if (a_key == GLFW_RELEASE && a_key_was_pressed)
		{
			a_key_was_pressed = false;
			animation.type = IDLE;
		}

		// Movement to the right
		if (d_key == GLFW_PRESS && a_key == GLFW_RELEASE)
		{
			if (isUnderMomentum && motion.velocity.x > 0)
			{
				// Add momentum boost if moving right due to a shot
				motion.velocity.x += momentum_boost;
			}
			else if (isUnderMomentum && motion.velocity.x < 0)
			{
				// Counter-strafe to slow down momentum to the left
				motion.velocity.x += momentum_slow;
			}
			else
			{
				// Regular right movement
				motion.velocity.x = movement_speed;
			}

			// Clamp to maximum velocity cap
			if (motion.velocity.x > max_velocity)
			{
				motion.velocity.x = max_velocity;
			}

			d_key_was_pressed = true;
			animation.type = WALK;
		}
		else if (d_key == GLFW_RELEASE && d_key_was_pressed)
		{
			d_key_was_pressed = false;
			animation.type = IDLE;
		}

		// If both A and D are pressed, stop horizontal 
		if (a_key == GLFW_PRESS && d_key == GLFW_PRESS)
		{
			motion.velocity.x = 0;
			a_key_was_pressed = false;
			d_key_was_pressed = false;
			animation.type = IDLE;
		}

		// Apply friction when no keys are pressed
		if (a_key == GLFW_RELEASE && d_key == GLFW_RELEASE)
		{
			if (isUnderMomentum)
			{
				motion.velocity.x *= friction;
				if (fabs(motion.velocity.x) < 1.f)
				{
					motion.velocity.x = 0;
				}
			}
			else
			{
				motion.velocity.x = 0; 
			}
		}

		// Jump
		if (space_key == GLFW_PRESS)
		{
			if(player.left_wall_jump)
			{
				motion.velocity.y -= jump_speed;
				motion.velocity.x = jump_speed;
				animation.type = JUMP;
			}
			else if(player.right_wall_jump)
			{
				motion.velocity.y -= jump_speed;
				motion.velocity.x = -jump_speed;
				animation.type = JUMP;
			}
			else if(player.is_on_ground)
			{
				motion.velocity.y -= jump_speed;
				animation.type = JUMP;
			}
		}

		// update on ground status
		if (motion.velocity.y >= 0)
		{
			// Update animation based on horizontal movement
			if (motion.velocity.x != 0)
				animation.type = WALK;
			else
				animation.type = IDLE;
		}
	}
}

void PlayerInputSystem::processMouseInput(Entity entity, Motion &motion, Weapon &weapon, Crosshair &ch, int button,
										  int action, GLFWwindow *window)
{

	if (registry.weapons.has(entity) && registry.animations.has(entity))
	{
		Weapon &weapon = registry.weapons.get(entity);
		Animation &animation = registry.animations.get(entity);

		if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
		{
			animation.type = ATTACK;
			std::cout << "Firing weapon" << std::endl;
			weapon_system.fire_weapon(motion, ch);
		}
		else if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
		{
			animation.type = IDLE;
		}

		if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS)
		{
			if (weapon.round_count < weapon.magazine_capactity)
			{
				weapon_system.reload_weapon();
			}
		}
	}
}
