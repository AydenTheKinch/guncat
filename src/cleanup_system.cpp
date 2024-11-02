#include "cleanup_system.hpp"

void CleanupSystem::cleanup_bullets()
{
	std::vector<Entity> bullet_entities(registry.bullets.entities);

	vec2 player_pos = registry.motions.get(registry.players.entities[0]).position;

	for (Entity e : bullet_entities){
		vec2 &position = registry.motions.get(e).position;

		if(distance(player_pos, position) > bullet_max_range_to_player)
		{
			registry.remove_all_components_of(e);
		}
	}
}

void CleanupSystem::cleanup()
{
	cleanup_bullets();
}