// internal
#include "ai_system.hpp"

void AISystem::step(float elapsed_ms)
{
	(void)elapsed_ms; // placeholder to silence unused warning until implemented

	// check if need to turn at end of patrol line
	ComponentContainer<Enemy> &enemy_container = registry.enemies;
	for (uint i = 0; i < enemy_container.components.size(); i++)
	{
		Enemy &enemy = enemy_container.components[i];
		Entity entity = enemy_container.entities[i];

		Motion &motion = registry.motions.get(entity);
		PatrolLine &patrolLine = registry.patrolLines.get(entity);

		if (motion.position.x <= patrolLine.bound1.x || motion.position.x >= patrolLine.bound2.x)
		{
			motion.scale.x *= -1;
			motion.velocity.x *= -1;
		}
		else 
		{
			// random direction change for M1 - TODO: replace in M2 with player detection ai logic
			if (random_int(0, 1000) < 5)
			{
				motion.scale.x *= -1;
				motion.velocity.x *= -1;
			}
		}
	}

}