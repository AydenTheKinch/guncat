// internal
#include "ai_system.hpp"
#include <glm/glm.hpp>

// AABB collision detection
// TODO: maybe clean up to merge with physics_system
bool playerDetection(PatrolBox &enemy, Motion &player)
{
	// get player collision box represented as two points: top left and bottom right
	vec2 player_top_left = {abs(player.position.x - player.scale.x / 2.f), 
		abs(player.position.y - player.scale.y / 2.f)};
	vec2 player_bottom_right = {abs(player.position.x + player.scale.x / 2.f), 
		abs(player.position.y + player.scale.y / 2.f)};

	bool collision_x = (player_bottom_right.x >= enemy.top_left_point.x) && 
		(player_top_left.x <= enemy.bottom_right_point.x);
	bool collision_y =
		(player_bottom_right.y >= enemy.top_left_point.y) && (player_top_left.y <= enemy.bottom_right_point.y);

	return collision_x && collision_y;
}

// checks if need to switch direction of patrol movement because too close to patrol box bounds
bool atPatrolBounds(Motion &motion, PatrolBox &patrolBox)
{
	return (motion.position.x <= patrolBox.top_left_point.x && motion.velocity.x < 0) ||
		(motion.position.x >= patrolBox.bottom_right_point.x && motion.velocity.x > 0);
}

// random direction change
void patrolState(Motion &motion, PatrolBox &patrolBox)
{
	if (atPatrolBounds(motion, patrolBox) || random_int(0, 1000) < 5)
	{
		motion.scale.x *= -1;
		motion.velocity.x *= -1;
	}
	else
	{
		float slowdownDistance = 100.0f; // Distance from boundary to start slowing down
		float minSpeed = 50.0f; // Slowest speed near the boundary
		float maxSpeed = 100.0f; // Normal speed away from boundaries
		float t = 1.0f;

		float distance_to_left = motion.position.x - patrolBox.top_left_point.x;
		float distance_to_right = patrolBox.bottom_right_point.x - motion.position.x;

		if (distance_to_left < slowdownDistance)
		{
			t = distance_to_left / slowdownDistance;
		}
		else if (distance_to_right < slowdownDistance)
		{
			t = distance_to_right / slowdownDistance;
		}
		float speed = minSpeed + t * (maxSpeed - minSpeed); //lerp
		float direction = motion.velocity.x / abs(motion.velocity.x);
		motion.velocity.x = speed * direction;
	}
}

void collideState(Motion &motion, PatrolBox &patrolBox, Motion &player_motion)
{
	if (patrolBox.patrol_line.x == 0)
	{
		// patrolling left / right
		float distance = player_motion.position.x - motion.position.x;
		if (!(abs(distance) < abs(player_motion.scale.x) / 2.f))
		{
			if ((motion.velocity.x == 0 || (motion.velocity.x < 0 && distance > 0) ||
			(motion.velocity.x > 0 && distance < 0)))
			{
			float direction = distance / abs(distance);
			bool add_velocity = motion.velocity.x == 0;
			motion.velocity.x = direction * (add_velocity * 100.f + !add_velocity * abs(motion.velocity.x));
			motion.scale.x = abs(motion.scale.x) * direction;
			}			
		}
		else
		{
			// within collision range, stop moving
			motion.velocity.x = 0;
		}
	}
	else
	{
		// patrolling up / down
		// not supported in M1
	}
}

void AISystem::step(float elapsed_ms)
{
	(void)elapsed_ms; // placeholder to silence unused warning until implemented

	// get player entity to determine enemy state
	assert(registry.players.entities.size() == 1); // assume only one player exists
	Entity player_entity = registry.players.entities.front();
	Motion &player_motion = registry.motions.get(player_entity);

	// check if need to turn at end of patrol line
	ComponentContainer<Enemy> &enemy_container = registry.enemies;
	for (uint i = 0; i < enemy_container.components.size(); i++)
	{
		Enemy &enemy = enemy_container.components[i];
		Entity entity = enemy_container.entities[i];
		Motion &motion = registry.motions.get(entity);
		PatrolBox &patrolBox = registry.patrolBoxes.get(entity);
		
		// rudimentary state machine
		switch (enemy.ai_state)
		{
			case AI_STATE::PATROL:
			{
				if (!playerDetection(patrolBox, player_motion))
				{
					patrolState(motion, patrolBox); 
				}
				else
				{
					float player_direction = (player_motion.position.x - motion.position.x) / 
						abs(player_motion.position.x - motion.position.x);
					if (player_direction * motion.velocity.x > 0)
					{
						// Move to collide state if player seen is direction of movement
						motion.velocity.x = player_direction * 100.f;
						enemy.ai_state = AI_STATE::COLLIDE;
					}
				}
				break;
			}
			case AI_STATE::COLLIDE:
			{
				if (playerDetection(patrolBox, player_motion))
				{
					collideState(motion, patrolBox, player_motion);
				}
				else
				{
					motion.velocity.x += (motion.velocity.x == 0) * 100.f;
					enemy.ai_state = AI_STATE::PATROL;
				}
				break;
			}
			case AI_STATE::SHOOT:
			{
				// TODO: implement after M1
				break;
			}
			case AI_STATE::RETREAT:
			{
				// TODO: implement after M1
				break;
			}
			default:
			{
				break;
			}
		}

		if (atPatrolBounds(motion, patrolBox))
		{
			motion.scale.x *= -1;
			motion.velocity.x *= -1;
		}
	
		
	}

}