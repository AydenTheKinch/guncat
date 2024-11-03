#pragma once

#include "common.hpp"
#include "tiny_ecs.hpp"
#include "components.hpp"
#include "tiny_ecs_registry.hpp"
#include "gravity_system.hpp"

// A simple physics system that moves rigid bodies and checks for collision
class PhysicsSystem
{
	GravitySystem gravity_system;

public:
	void step(float elapsed_ms);

	PhysicsSystem();

	vec2 get_bounding_box_2(const Motion &motion);
};
