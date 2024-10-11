#pragma once
#include "tiny_ecs_registry.hpp"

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
	
	Entity equipped_weapon;

private:
	float recoil_timer;
	float recoil_distance;
};

extern WeaponSystem weapon_system;
