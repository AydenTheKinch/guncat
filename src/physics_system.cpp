// internal
#include "physics_system.hpp"

PhysicsSystem::PhysicsSystem()
{
	gravity_system = GravitySystem();
}

void PhysicsSystem::step(float elapsed_ms)
{
	gravity_system.step(elapsed_ms);
}