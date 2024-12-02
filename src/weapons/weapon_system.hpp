#pragma once
#include <SDL.h>
#include <SDL_mixer.h>
#include <unordered_set>
#include "engine/tiny_ecs_registry.hpp"
#include "world/world_system.hpp"

class WeaponSystem
{
public:
	WeaponSystem();

	// update the weapon's position based on the player's
	void updateWeaponPosition(Entity weapon, Entity player);

	// update the weapon's angle
	void updateWeaponAngle(Entity weapon, float angle);

	// setter for equipped_weapon
	void set_equipped_weapon(Entity weapon);

	void set_crosshair(Entity crosshair);


	// getter for equipped_weapon
	Entity get_equipped_weapon() const;

	void fire_weapon(Motion &motion, Crosshair &crosshair);

	void reload_weapon(Weapon &e);

	void step(float elapsed_ms, WorldSystem &world);

	std::vector<Entity> available_weapons;

	
	Entity equipped_weapon;

	Entity crosshair;

	WEAPON_TYPE equipped_weapon_type = WEAPON_TYPE::RIFLE;

	int equipped_weapon_index = 0;

private:


	float recoil_timer;
	float recoil_distance;
	Mix_Chunk *gunshot_sound;
	Mix_Chunk *empty_mag_sound;
	Mix_Chunk *weapon_reload_sound;
	Mix_Chunk *grenade_explosion;
	Mix_Chunk *grenade_launcher_fire_sound;

	std::unordered_set<unsigned int> reloaded_text_entities;
};

extern WeaponSystem weapon_system;
