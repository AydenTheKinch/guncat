// internal
#include "physics_system.hpp"
#include "world_init.hpp"
#include "gravity_system.hpp"

PhysicsSystem::PhysicsSystem() { gravity_system = GravitySystem(); }

// Returns the local bounding coordinates scaled by the current size of the entity
vec2 get_bounding_box(const Motion& motion)
{
	// abs is to avoid negative scale due to the facing direction.
	return { abs(motion.scale.x), abs(motion.scale.y) };
}


bool collides(const Motion &motion1, const Motion &motion2)
{
	// Get bounding boxes
	vec2 box1 = get_bounding_box(motion1);
	vec2 box2 = get_bounding_box(motion2);

	// Check for AABB overlap
	bool collision_x = abs(motion1.position.x - motion2.position.x) <= (box1.x / 2.f + box2.x / 2.f);
	bool collision_y = abs(motion1.position.y - motion2.position.y) <= (box1.y / 2.f + box2.y / 2.f);

	return collision_x && collision_y;
}


void PhysicsSystem::step(float elapsed_ms)
{
	// Move fish based on how much time has passed, this is to (partially) avoid
	// having entities move at different speed based on the machine.
	auto &motion_registry = registry.motions;
	for (Entity entity : motion_registry.entities)
	{
		// small update to skip some math
		if (registry.obstacles.has(entity))
		{
			continue;
		}
		Motion &motion = motion_registry.get(entity);

		float step_seconds = elapsed_ms / 1000.f;

		motion.position += motion.velocity * step_seconds;

	}

	// Check for collisions between all moving entities
    ComponentContainer<Motion> &motion_container = registry.motions;
	for(uint i = 0; i<motion_container.components.size(); i++)
	{
		Entity entity_i = motion_container.entities[i];
		// small update to skip some of the n2 runtime
		if (registry.obstacles.has(entity_i))
		{
			continue;
		}
		Motion &motion_i = motion_container.components[i];
		// note starting j at i+1 to compare all (i,j) pairs only once (and to not compare with itself)
		for(uint j = i+1; j<motion_container.components.size(); j++)
		{
			Motion& motion_j = motion_container.components[j];
			if (collides(motion_i, motion_j))
			{
				Entity entity_j = motion_container.entities[j];
				// Create a collisions event
				// We are abusing the ECS system a bit in that we potentially insert muliple collisions for the same entity
				registry.collisions.emplace_with_duplicates(entity_i, entity_j);
				registry.collisions.emplace_with_duplicates(entity_j, entity_i);
			}
		}
	}
}