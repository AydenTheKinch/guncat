#include <stdexcept>

#include "weapon_system.hpp"
#include "tiny_ecs_registry.hpp"

WeaponSystem weapon_system;

WeaponSystem::WeaponSystem(): 
	recoil_timer(20.0f), // Initialize recoil_timer
	recoil_distance(200.0f) // Initialize recoil_distance 
{}

// setter for equipped_weapon
void WeaponSystem::set_equipped_weapon(Entity weapon)
{
	equipped_weapon = weapon;
}

// getter for equipped_weapon
Entity WeaponSystem::get_equipped_weapon() const
{
	return equipped_weapon;
}

// update the weapon's position based on the player's
void WeaponSystem::updateWeaponPosition(Entity weapon, Entity player)
{

	if (registry.motions.has(weapon) && registry.motions.has(player))
	{
		Motion &player_motion = registry.motions.get(player);
		Motion &weapon_motion = registry.motions.get(weapon);
		weapon_motion.position = player_motion.position + vec2(-10.0f, 15.0f); // offset
	}
}

// update the weapon's angle
void WeaponSystem::updateWeaponAngle(Entity weapon, float angle)
{
	if (registry.motions.has(weapon))
	{
		Motion &weapon_motion = registry.motions.get(weapon);
		weapon_motion.angle = angle;
	}
}

// handles recoil movements, unfinished
void WeaponSystem::updateRecoil(float elapsed_ms, Entity weapon)
{
	throw std::runtime_error("updateRecoil is not fully implemented yet.");

	if (recoil_timer > 0.0f)
	{
		recoil_timer -= elapsed_ms;
		if (recoil_timer <= 0.0f && registry.motions.has(weapon))
		{
			Motion &weapon_motion = registry.motions.get(weapon);

			float recoil_angle = weapon_motion.angle;
			vec2 local_recoil_dir = {cos(recoil_angle), sin(recoil_angle)};

			weapon_motion.position += local_recoil_dir * recoil_distance;
		}
	}
}
