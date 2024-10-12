#pragma once

#include "common.hpp"
#include "tiny_ecs.hpp"
#include "render_system.hpp"

// These are hardcoded to the dimensions of the entity texture
// BB = bounding box
const float PLAYER_BB_WIDTH  = 122.f;
const float PLAYER_BB_HEIGHT = 112.f;
const float FLOOR_BB_WIDTH = 1024.f * 1.25;
const float FLOOR_BB_HEIGHT = (1024.f / 4) * 1.25;
const float ENEMY_FLYER_BB_WIDTH = 104.f;
const float ENEMY_FLYER_BB_HEIGHT = 116.f;
const float ENEMY_CHARGER_BB_WIDTH = 110.f;
const float ENEMY_CHARGER_BB_HEIGHT = 97.f;
const float ENEMY_BULLET_BB_WIDTH = 53.f;
const float ENEMY_BULLET_BB_HEIGHT = 53.f;
const float WEAPON_BB_WIDTH = 164.f;
const float WEAPON_BB_HEIGHT = 67.f;
const float WALL_BB_WIDTH = (1024.f / 4) * 1.25;
const float WALL_BB_HEIGHT = 1024.f * 1.25;


// the player
Entity createPlayer(RenderSystem* renderer, vec2 pos);

// the prey
Entity createFish(RenderSystem* renderer, vec2 position);

// the floor
Entity createFloor(RenderSystem* renderer, vec2 position);

// the wall
Entity createWall(RenderSystem *renderer, vec2 position);

Entity createCeiling(RenderSystem *renderer, vec2 position);

// the crosshair
Entity createCrosshair();

Entity createWeapon(RenderSystem *renderer, vec2 pos, float damage, float rate_of_fire, float recoil, int magazine_capacity, float reload_time);

// the flyer enemy 
// TODO: probably overload it to support multiple enemy types
Entity createEnemyFlyer(RenderSystem *renderer, vec2 pos, vec2 left_point, vec2 right_point);

// a red line for debugging purposes
Entity createLine(vec2 position, vec2 size);

// a egg
Entity createEgg(vec2 pos, vec2 size);
