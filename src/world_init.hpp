#pragma once

#include "common.hpp"
#include "tiny_ecs.hpp"
#include "render_system.hpp"

// These are hardcoded to the dimensions of the entity texture
// BB = bounding box
const float PLAYER_BB_WIDTH  = 128.f;
const float PLAYER_BB_HEIGHT = 128.f;
const float FLOOR_BB_WIDTH   = 1024.f;	
const float FLOOR_BB_HEIGHT  = 1024.f;

// the player
Entity createPlayer(RenderSystem* renderer, vec2 pos);

// the prey
Entity createFish(RenderSystem* renderer, vec2 position);

// the floor
Entity createFloor(RenderSystem* renderer, vec2 position);

// the crosshair
Entity createCrosshair();

Entity createWeapon(float damage, float rpm, float recoil);

// a red line for debugging purposes
Entity createLine(vec2 position, vec2 size);

// a egg
Entity createEgg(vec2 pos, vec2 size);
