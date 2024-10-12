#include <stdexcept>

#include "weapon_system.hpp"
#include "tiny_ecs_registry.hpp"
#include "bullet_system.hpp"
#include <SDL.h>
#include <SDL_mixer.h>

WeaponSystem weapon_system;


WeaponSystem::WeaponSystem(): 
	recoil_timer(20.0f), // Initialize recoil_timer
	recoil_distance(200.0f) // Initialize recoil_distance 

{
	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) == -1)
	{
		fprintf(stderr, "Failed to open audio device");
	}
	gunshot_sound = Mix_LoadWAV(audio_path("gunshot_sound.wav").c_str());
	empty_mag_sound = Mix_LoadWAV(audio_path("mag_empty_sound.wav").c_str());
	weapon_reload_sound = Mix_LoadWAV(audio_path("weapon_reload_sound.wav").c_str());
}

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

void WeaponSystem::fire_weapon(Motion &motion, Crosshair & ch) {
	Weapon &weapon = registry.weapons.get(equipped_weapon);

	if (weapon.round_count > 0)
	{

		//change player motion.velocity
		motion.velocity += ch.direction * -1.0f * weapon.recoil;
		std::cout << "Fire! " << std::endl;
		weapon.round_count -= 1;
		std::cout << "Mag capacity :" << weapon.round_count << "/" << weapon.magazine_capactity << std::endl;

		bullet_system.spawn_bullet(BulletType::ROUND_BULLET);
		Mix_PlayChannel(-1, gunshot_sound, 0);
	}
	else if (weapon.reload_active == false)
	{
		Mix_PlayChannel(-1, empty_mag_sound, 0);
		std::cout << "Mag empty " << std::endl;
	}
}

void WeaponSystem::reload_weapon()
{ 
	Weapon &weapon = registry.weapons.get(equipped_weapon);
	if (weapon.reload_active == false && (weapon.round_count != weapon.magazine_capactity))
	{
		std::cout << "reload active" << std::endl;
		weapon.reload_active = true;
		Mix_PlayChannel(-1, weapon_reload_sound, 0);
	} 


}

void WeaponSystem::step(float elapsed_ms) {

	Weapon &weapon = registry.weapons.get(equipped_weapon);
	
	//Reload functionality
	if (weapon.reload_active == true)
	{
		
		weapon.reload_timer -= elapsed_ms;
		//std::cout << weapon.reload_timer << std::endl;
		if (weapon.reload_timer <= 0)
		{
			weapon.round_count = weapon.magazine_capactity;
			weapon.reload_active = false;
			weapon.reload_timer = weapon.reload_time_ms;
		}
		
	}

}
