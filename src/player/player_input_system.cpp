// PlayerInput.cpp
//#include <GLFW/glfw3.h>
#include "player_input_system.hpp"
#include "engine/tiny_ecs_registry.hpp"
#include "loader/LoaderSystem.hpp"
#include "weapons/weapon_system.hpp"
#include "world/world_system.hpp"

bool inputs[3] = {0};

enum input
{
	A,
	D,
	SHIFT,
	F,
};

PlayerInputSystem::PlayerInputSystem()
{
	jump_sound = Mix_LoadWAV(audio_path("jump_sound.wav").c_str());
	weapon_swap_sound = Mix_LoadWAV(audio_path("weapon_swap_sound.wav").c_str());
}
// modified to take another entity so that we can get player animation.
void PlayerInputSystem::processKeyInput(Entity entity, Motion &motion, int key, int action, GLFWwindow *window)
{
	int a_key = glfwGetKey(window, GLFW_KEY_A);
	int d_key = glfwGetKey(window, GLFW_KEY_D);
	int shift_key = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT);

	Player &player = registry.players.get(registry.players.entities[0]);
	Animation &animation = registry.animations.get(entity);
	SpinCoolDown &coolDown = registry.spinCoolDown.get(registry.players.entities[0]);

	if (key == GLFW_KEY_A)
	{
		if (action == GLFW_PRESS)
		{
			inputs[A] = 1;
		}
		if (action == GLFW_RELEASE)
		{
			inputs[A] = 0;
		}
	}
	else if (key == GLFW_KEY_D)
	{
		if (action == GLFW_PRESS)
		{
			inputs[D] = 1;
		}
		if (action == GLFW_RELEASE)
		{
			inputs[D] = 0;
		}
	}
	else if (key == GLFW_KEY_F && action == GLFW_PRESS)
	{
		fps_toggle = !fps_toggle;
	}
	else if (key == GLFW_KEY_LEFT_SHIFT)
	{
		if (action == GLFW_PRESS)
		{

			if (coolDown.cooldown_timer <= 0.f )
			{
				if (!player.reflect_active)
				{
					inputs[SHIFT] = 1;
					player.reflect_active = true;
					coolDown.cooldown_timer = coolDown.cooldown_duration;
					std::cout << "Spin activated" << std::endl;
				}
			}
		}
		else
		{
			inputs[SHIFT] = 0;
			player.reflect_active = false;
		}
	}

	if (key == GLFW_KEY_1)
	{
		//Mix_PlayChannel(-1, weapon_swap_sound, 0);
		//weapon_system.equipped_weapon_type = RIFLE;
		weapon_system.set_equipped_weapon(weapon_system.available_weapons[0]);
		/*world_system.equipped_weapon = weapon_system.get_equipped_weapon();*/
		std::cout << weapon_system.equipped_weapon << std::endl;
	}
	if (key == GLFW_KEY_2)
	{
		if(!loader.is_grenade_found()) return;
		//Mix_PlayChannel(-1, weapon_swap_sound, 0);
		//weapon_system.equipped_weapon_type = GRENADE_LAUNCHER;
		weapon_system.set_equipped_weapon(weapon_system.available_weapons[1]);
		/*world_system.equipped_weapon = weapon_system.get_equipped_weapon();*/
		std::cout << weapon_system.equipped_weapon << std::endl;
	}
	//if(key == GLFW_KEY_3)
	//{
	//	// Mix_PlayChannel(-1, weapon_swap_sound, 0);
	//	// weapon_system.equipped_weapon_type = GRENADE_LAUNCHER;
	//	weapon_system.set_equipped_weapon(weapon_system.available_weapons[2]);
	//	/*world_system.equipped_weapon = weapon_system.get_equipped_weapon();*/
	//	std::cout << weapon_system.equipped_weapon << std::endl;
	//}

	//if (key == GLFW_KEY_E && action == GLFW_PRESS) // Move to the next weapon
	//{
	//	// Increment the equipped weapon index, wrapping around if it exceeds the last index
	//	weapon_system.equipped_weapon_index =
	//		(weapon_system.equipped_weapon_index + 1) % weapon_system.available_weapons.size();

	//	// Update the equipped weapon
	//	weapon_system.set_equipped_weapon(weapon_system.available_weapons[weapon_system.equipped_weapon_index]);
	//	std::cout << "Equipped weapon: " << weapon_system.equipped_weapon_index << std::endl;
	//}
	//else if (key == GLFW_KEY_Q && action == GLFW_PRESS) // Move to the previous weapon
	//{
	//	// Decrement the equipped weapon index, wrapping around if it goes below zero
	//	weapon_system.equipped_weapon_index =
	//		(weapon_system.equipped_weapon_index - 1 + weapon_system.available_weapons.size()) %
	//		weapon_system.available_weapons.size();

	//	// Update the equipped weapon
	//	weapon_system.set_equipped_weapon(weapon_system.available_weapons[weapon_system.equipped_weapon_index]);
	//	std::cout << "Equipped weapon: " << weapon_system.equipped_weapon_index << std::endl;
	//}

	if (key == GLFW_KEY_R && action == GLFW_PRESS)
	{
		Weapon &weapon = registry.weapons.get(weapon_system.equipped_weapon);
		if (weapon.round_count < weapon.magazine_capactity)
		{
			weapon_system.reload_weapon(weapon);
		}
	}

	// Update the space key for jumping
	int space_key = glfwGetKey(window, GLFW_KEY_SPACE);
	float jump_speed = 500.02f;

	if (space_key == GLFW_PRESS)
	{
		if (player.left_wall_jump)
		{
			
			motion.velocity.y -= jump_speed;
			if (motion.velocity.y < -2000.f)
			{
				motion.velocity.y = -2000.f;
			}
			motion.velocity.x = jump_speed;
			animation.type = JUMP;
			Mix_PlayChannel(-1, jump_sound, 0);
		}
		else if (player.right_wall_jump)
		{
			motion.velocity.y -= jump_speed;
			if (motion.velocity.y < -2000.f)
			{
				motion.velocity.y = -2000.f;
			}
			motion.velocity.x = -jump_speed;
			animation.type = JUMP;
			Mix_PlayChannel(-1, jump_sound, 0);
		}
		else if (player.is_on_ground)
		{
			motion.velocity.y -= jump_speed;
			animation.type = JUMP;
			Mix_PlayChannel(-1, jump_sound, 0);
		}
		else if (player.reflect_active)
		{
			player.reflect_active = false;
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
			/*std::cout << "click explode grenade" << std::endl;*/
			if (weapon.weapon_type == GRENADE_LAUNCHER && weapon.round_count == 0 && weapon.reload_active == false)
			{
				std::cout << "weapon type" << std::endl;
				for (Entity entity : registry.grenades.entities)
				{
					std::cout << "1" << std::endl;
					std::cout << entity << std::endl;
					Timer &grenade_timer = registry.timers.get(entity);
					grenade_timer.time_left_ms = 0.0;
				}
			}
			if (weapon.round_count == 0 || weapon.reload_active == true)
			{
				return;
			}
			animation.type = ATTACK;
			std::cout << "Firing weapon" << std::endl;
			weapon_system.fire_weapon(motion, ch);

		}
		else if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
		{
			animation.type = IDLE;
		}
		
		if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_RELEASE)
		{
			Weapon &weapon = registry.weapons.get(weapon_system.equipped_weapon);
			if (weapon.round_count < weapon.magazine_capactity)
			{
				weapon_system.reload_weapon(weapon);
			}
			
		}

	}

}

void PlayerInputSystem::step(float elapsed_ms_since_last_update)
{

	Motion &motion = registry.motions.get(registry.players.entities[0]);

	float movement_speed = 200.f;
	float momentum_boost = 10.f;
	float momentum_slow = 10.f; 
	float max_velocity = 4000.f;
	//float friction = 0.995f; 

	bool isUnderMomentum = fabs(motion.velocity.x) > movement_speed;

	// Check the state of the A, D and shift keys
	Entity entity = registry.players.entities[0];
	Player &player = registry.players.get(registry.players.entities[0]);
	Animation &animation = registry.animations.get(entity);
	SpinCoolDown &coolDown = registry.spinCoolDown.get(registry.players.entities[0]);

	// makes sure no movements are happening when player is dead
	if (player.is_dead)
	{
		clear_inputs();
	}

	// cooldown timer
	if (coolDown.cooldown_timer > 0.f)
	{
		coolDown.cooldown_timer -= elapsed_ms_since_last_update;
		if (coolDown.cooldown_timer <= 0.f)
		{
			coolDown.cooldown_timer = 0.f;
			std::cout << "spin ready" << std::endl;
		}
	}

	if (inputs[A] && !inputs[D])
	{

		// Movement to the left
		if (isUnderMomentum && motion.velocity.x < 0)
		{
			motion.velocity.x -= momentum_boost;
		}
		else if (isUnderMomentum && motion.velocity.x > 0)
		{
			motion.velocity.x -= momentum_slow;
		}
		else
		{
			motion.velocity.x = -movement_speed;
		}
		// Clamp to maximum velocity
		if (motion.velocity.x < -max_velocity)
		{
			motion.velocity.x = -max_velocity;
		}
		animation.type = WALK;

		if (inputs[SHIFT])
		{
			animation.type = SPIN;
		}
	}
	else if (inputs[D] && !inputs[A])
	{

		// Movement to the right
		if (isUnderMomentum && motion.velocity.x > 0)
		{
			motion.velocity.x += momentum_boost;
		}
		else if (isUnderMomentum && motion.velocity.x < 0)
		{
			motion.velocity.x += momentum_slow;
		}
		else
		{
			motion.velocity.x = movement_speed;
		}
		// Clamp to maximum velocity
		if (motion.velocity.x > max_velocity)
		{
			motion.velocity.x = max_velocity;
		}
		animation.type = WALK;

		if (inputs[SHIFT])
		{
			animation.type = SPIN;
		}
	}
	else if (inputs[A] && inputs[D])
	{
		// If both A and D are pressed, stop horizontal movement
		motion.velocity.x = 0;
		animation.type = IDLE;

		if (player.reflect_active)
		{
			player.reflect_active = false;
		}
	}

	if (inputs[SHIFT])
	{
		animation.type = SPIN;
	}

	//else if (!inputs[A] && !inputs[D])
	//{
	//	// Apply friction when no keys are pressed
	//	if (isUnderMomentum)
	//	{
	//		//motion.velocity.x *= friction;
	//		//if (fabs(motion.velocity.x) < 1.f)
	//		//{
	//		//	motion.velocity.x = 0;
	//		//}
	//	}
	//	else
	//	{
	//		//motion.velocity.x = 0;
	//		//animation.type = IDLE;
	//	}
	//}
}

void PlayerInputSystem::clear_inputs()
{
	inputs[A] = 0;
	inputs[D] = 0;
	inputs[SHIFT] = 0;
}
