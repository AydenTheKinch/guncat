#pragma once
#include "tiny_ecs_registry.hpp"
#include <SDL.h>
#include <SDL_mixer.h>
class WeaponSystem
{
public:
	WeaponSystem();

	// update the weapon's position based on the player's
	void updateWeaponPosition(Entity weapon, Entity player);

	// update the weapon's angle
	void updateWeaponAngle(Entity weapon, float angle);

	// handles recoil movements
	void updateRecoil(float elapsed_ms, Entity weapon);

	// setter for equipped_weapon
	void set_equipped_weapon(Entity weapon);

	// getter for equipped_weapon
	Entity get_equipped_weapon() const;

	void fire_weapon(Motion &motion, Crosshair &crosshair);

	void reload_weapon();

	void step(float elapsed_ms);
	
	Entity equipped_weapon;

private:
	float recoil_timer;
	float recoil_distance;
	Mix_Chunk *gunshot_sound;
	Mix_Chunk *empty_mag_sound;
	Mix_Chunk *weapon_reload_sound;

};

extern WeaponSystem weapon_system;
