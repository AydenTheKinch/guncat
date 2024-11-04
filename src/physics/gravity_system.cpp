#include "physics/gravity_system.hpp"
#include "engine/components.hpp"
#include "engine/tiny_ecs.hpp"
#include "engine/tiny_ecs_registry.hpp"

bool should_fall(Entity entity)
{
	// Will get fixed once PR on wall jump is merged in to access falling attributes and such.

	return true;

	if (registry.motions.has(entity))
	{
		float y_pos = registry.motions.get(entity).position.y;
		if (y_pos <  window_height_px)
		{ // since no collision yet, we just check if entity is in the air
			return true;
		}
	}
}

void update_fall_gravity(const Entity &entity, const float elapsed_ms)
{
	Gravity &gravity = registry.gravities.get(entity);

	float adjusted_gravity = gravity.gravity * elapsed_ms / 1000;
	float &y_velocity = registry.motions.get(entity).velocity.y;

	if (y_velocity < gravity.terminal_velocity)
	{
		y_velocity = std::min(y_velocity + adjusted_gravity, gravity.terminal_velocity);
	}
}

void reset_gravity(const Entity &entity)
{
	if (registry.motions.has(entity))
	{
		Motion &motion = registry.motions.get(entity);
		motion.velocity.y = 0;
	}
}

void GravitySystem::step(const float elapsed_ms)
{
	std::vector<Entity> &gravity_entities = registry.gravities.entities;

	for (Entity &entity : gravity_entities)
	{
		if (should_fall(entity))
		{
			update_fall_gravity(entity, elapsed_ms);
		}
		else
		{
			reset_gravity(entity);
		}
	}
}
