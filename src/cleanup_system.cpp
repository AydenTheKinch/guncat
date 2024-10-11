#include "cleanup_system.hpp"

void CleanupSystem::cleanup_bullets()
{
	std::vector<Entity> bullet_entities(registry.bullets.entities);

	for (Entity e : bullet_entities){
		vec2 &position = registry.motions.get(e).position;

		if(position.x > window_width_px || position.x < 0 || position.y > window_height_px || position.y < 0)
		{
			registry.remove_all_components_of(e);
		}
	}
}

void CleanupSystem::cleanup()
{
	cleanup_bullets();
}