#include "invincibility_system.hpp"
#include "engine/components.hpp"
#include "engine/tiny_ecs.hpp"
#include "engine/tiny_ecs_registry.hpp"

InvincibilitySystem invincibility_system;

void InvincibilitySystem::step(const float elapsed_ms)
{
	if (registry.players.get(registry.players.entities[0]).is_dead)
	{
		return;
	}

	for(Entity e : registry.invincibilityTimers.entities)
	{
		InvincibilityTimer &invincibility = registry.invincibilityTimers.get(e);
		invincibility.counter_ms -= elapsed_ms;

		float time_left = invincibility.counter_ms;
		float original_time = invincibility.original_time;

		if (time_left <= 0)
		{
			registry.invincibilityTimers.remove(e);
		}

		if(registry.opacities.has(e))
		{
			float &opacity = registry.opacities.get(e);
			if(time_left <= 0)
			{
				opacity = 1.f;
			}
			else
			{
				opacity = fabs(sin(time_left/original_time * M_PI * 3)); // 6 blinks during the invincibility period
			}
		}
	}
}
