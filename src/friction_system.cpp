#include "friction_system.hpp"
#include "components.hpp"
#include "tiny_ecs.hpp"
#include "tiny_ecs_registry.hpp"

FrictionSystem friction_system;

void ground_friction(const float elapsed_ms, Motion &motion, Friction &friction)
{
	float friction_force = friction.ground_friction * elapsed_ms/1000;

	motion.velocity.x -= motion.velocity.x * friction_force;

	if(fabs(motion.velocity.x) <= 5.f)
	{
		motion.velocity.x = 0.f;
	}
}

void air_friction(const float elapsed_ms, Motion &motion, Friction &friction)
{
	float friction_force = friction.air_friction * elapsed_ms/1000;

	motion.velocity.x -= motion.velocity.x * friction_force;

	if(fabs(motion.velocity.x) <= 5.f)
	{
		motion.velocity.x = 0.f;
	}
}

//Assumption is only the player has friction
void FrictionSystem::step(const float elapsed_ms)
{
	Player &player_info = registry.players.get(registry.players.entities[0]);
	Motion &player_motion = registry.motions.get(registry.players.entities[0]);
	Friction &player_friction = registry.frictions.get(registry.players.entities[0]);
	Animation &animation = registry.animations.get(registry.players.entities[0]);

	if(player_info.is_on_ground)
		ground_friction(elapsed_ms, player_motion, player_friction);
	else
		air_friction(elapsed_ms, player_motion, player_friction);

	if (player_motion.velocity.y >= 0)
	{
		// Update animation based on horizontal movement
		if (fabs(player_motion.velocity.x) >= 0.5)
			animation.type = WALK;
		else
			animation.type = IDLE;
	}
}
