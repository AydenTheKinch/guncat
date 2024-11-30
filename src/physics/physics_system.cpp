// internal
#include "physics_system.hpp"
#include "world/world_init.hpp"
#include "physics/gravity_system.hpp"

PhysicsSystem::PhysicsSystem() { gravity_system = GravitySystem(); }

// Returns the local bounding coordinates scaled by the current size of the entity
vec2 get_bounding_box(const Motion& motion)
{
	// abs is to avoid negative scale due to the facing direction.
	return { abs(motion.scale.x), abs(motion.scale.y) };
}

vec2 PhysicsSystem::get_bounding_box_2(const Motion &motion)
{
	// abs is to avoid negative scale due to the facing direction.
	return {abs(motion.scale.x), abs(motion.scale.y)};
}


bool rectangleCollides(const Motion &motion1, const Motion &motion2)
{
	// Get bounding boxes
	vec2 box1 = get_bounding_box(motion1);
	vec2 box2 = get_bounding_box(motion2);

	// Check for AABB overlap
	bool collision_x = abs(motion1.position.x - motion2.position.x) <= (box1.x / 2.f + box2.x / 2.f);
	bool collision_y = abs(motion1.position.y - motion2.position.y) <= (box1.y / 2.f + box2.y / 2.f);

	return collision_x && collision_y;
}

bool circleCollides(const Motion &motion1, const Motion &motion2)
{
	vec2 dp = motion1.position - motion2.position;
	float dist_squared = dot(dp, dp);
	const vec2 other_bonding_box = get_bounding_box(motion1) / 2.f;
	const float other_r_squared = dot(other_bonding_box, other_bonding_box);
	const vec2 my_bonding_box = get_bounding_box(motion2) / 2.f;
	const float my_r_squared = dot(my_bonding_box, my_bonding_box);
	const float r_squared = max(other_r_squared, my_r_squared);
	if (dist_squared < r_squared)
		return true;
	return false;
}


std::vector<vec2> transformVertices(const std::vector<ColoredVertex> &cat_vertices, const Transform &transform)
{
	std::vector<vec2> transformed_vertices;
	for (const auto &vertex : cat_vertices)
	{
		vec3 transformed_vertex = transform.mat * vec3(vertex.position.x, vertex.position.y, 1.0f);
		vec2 vec = {transformed_vertex.x, transformed_vertex.y};
		transformed_vertices.push_back(vec);
	}
	return transformed_vertices;
}
bool catMeshCollides(Mesh& cat_mesh, const Motion& player_motion, const Motion& motion, float &left_most_collision, float &right_most_collision, float &upper_most_collision, float &bottom_most_collision) {
	Transform transform;
	transform.translate(player_motion.position);
	transform.rotate(player_motion.angle);
	transform.scale(player_motion.scale);

	std::vector<vec2> transformed_vertices = transformVertices(cat_mesh.vertices, transform);

	bool collision = false;

	vec2 bounding_box = get_bounding_box(motion);
	for (vec2 vertex : transformed_vertices) {
		if (vertex.y < motion.position.y + (bounding_box.y / 2) && vertex.y > motion.position.y - (bounding_box.y / 2) &&
			vertex.x < motion.position.x + (bounding_box.x / 2) && vertex.x > motion.position.x - (bounding_box.x / 2)) {
			left_most_collision = std::min(left_most_collision, vertex.x);
			right_most_collision = std::max(right_most_collision, vertex.x);
			upper_most_collision = std::min(upper_most_collision, vertex.y);
			bottom_most_collision = std::max(bottom_most_collision, vertex.y);

			collision = true;
		}
	}

	return collision;

}

void reflectBullet(Entity& bullet) {
	Motion &bullet_motion = registry.motions.get(bullet);
	bullet_motion.velocity = -bullet_motion.velocity * 3.0f;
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


	ComponentContainer<Motion> &motion_container = registry.motions;
	
	

	// Check for collisions between all moving entities
	// TODO: This has N^2 runtime because it checks every tile with every other tile; should FIX!
	Entity entity_p = registry.players.entities[0];
	Player &player = registry.players.get(entity_p);
	Motion &player_motion = motion_container.get(entity_p);

	 for (Entity bullet : registry.enemyBullets.entities)
	{
		Motion &bullet_motion = registry.motions.get(bullet);
		vec2 player_pos = player_motion.position;
		vec2 bullet_pos = bullet_motion.position;
		float range = distance(player_pos, bullet_pos);

		// If bullet is within reflect range
		if (range <= reflect_distance)
		{
			EnemyBullet &enemy_bullet = registry.enemyBullets.get(bullet);

			// Check if player is actively reflecting
			if (player.reflect_active && !enemy_bullet.reflected)
			{
				reflectBullet(bullet);
				enemy_bullet.reflected = true;			}
		}
	}

	std::vector<Entity> collision_entities;

	// Add all player entities
	collision_entities.insert(collision_entities.end(), registry.players.entities.begin(),
							  registry.players.entities.end());

	// Add all bullet entities
	collision_entities.insert(collision_entities.end(), registry.bullets.entities.begin(),
							  registry.bullets.entities.end());

	// Add all enemy bullet entities
	collision_entities.insert(collision_entities.end(), registry.enemyBullets.entities.begin(),
							  registry.enemyBullets.entities.end());

	// Add grenade entities
	collision_entities.insert(collision_entities.end(), registry.grenades.entities.begin(),
							  registry.grenades.entities.end());


	for(uint i = 0; i<collision_entities.size(); i++)
	{
		Entity entity_i = collision_entities[i];
		Motion &motion_i = motion_container.get(entity_i);

		if(distance(player_motion.position, motion_i.position) > (window_height_px + window_width_px) / 2 + 500)
		{
			continue;
		}

		// note starting j at i+1 to compare all (i,j) pairs only once (and to not compare with itself)
		for(uint j = 0; j<motion_container.components.size(); j++)
		{
			Motion& motion_j = motion_container.components[j];
			if (rectangleCollides(motion_i, motion_j))
			{
				Entity entity_j = motion_container.entities[j];

				float collision_points[4] = {std::numeric_limits<float>::max(), -std::numeric_limits<float>::max(), std::numeric_limits<float>::max(), -std::numeric_limits<float>::max()};

				// special boss circle collision
				if (registry.bossEnemies.entities.size() > 0 &&
					(registry.bossEnemies.has(entity_i) || registry.bossEnemies.has(entity_j)))
				{
					float boss_radius = 500.f / 2;
					float other_radius = 0.f;
					
					if (!registry.players.has(entity_i) && !registry.players.has(entity_j))
					{
						// boss - bullet collision
						if (!registry.bossEnemies.has(entity_i))
						{
							other_radius = max(motion_i.scale.x, motion_i.scale.y) / 2;
						}
						else
						{
							other_radius = max(motion_j.scale.x, motion_j.scale.y) / 2;
						}
					}
					else
					{
						// boss - player collision
						other_radius = 100.f / 2;
					}

					vec2 diff = motion_i.position - motion_j.position;
					float dist_sq = dot(diff, diff);
					float r_sq = (boss_radius + other_radius) * (boss_radius + other_radius);

					if (dist_sq <= r_sq)
					{
						registry.collisions.emplace_with_duplicates(entity_i, entity_j);
						registry.collisions.emplace_with_duplicates(entity_j, entity_i);
					}
					continue;
				}

				// normal collision
				if (!registry.players.has(entity_i) && !registry.players.has(entity_j))
				{
					registry.collisions.emplace_with_duplicates(entity_i, entity_j);
					registry.collisions.emplace_with_duplicates(entity_j, entity_i);
				}
				else if (registry.players.has(entity_i) && catMeshCollides(*registry.meshPtrs.get(entity_i), motion_i, motion_j, collision_points[0], collision_points[1], collision_points[2], collision_points[3]))
				{
					Collision &cat_collision = registry.collisions.emplace_with_duplicates(entity_i, entity_j);
					cat_collision.left_most_collision = collision_points[0];
					cat_collision.right_most_collision = collision_points[1];
					cat_collision.upper_most_collision = collision_points[2];
					cat_collision.bottom_most_collision = collision_points[3];
					registry.collisions.emplace_with_duplicates(entity_j, entity_i);	
				}
				else if (registry.players.has(entity_j) && catMeshCollides(*registry.meshPtrs.get(entity_j), motion_i, motion_j, collision_points[0], collision_points[1], collision_points[2], collision_points[3]))
				{
					Collision &cat_collision = registry.collisions.emplace_with_duplicates(entity_i, entity_j);
					cat_collision.left_most_collision = collision_points[0];
					cat_collision.right_most_collision = collision_points[1];
					cat_collision.upper_most_collision = collision_points[2];
					cat_collision.bottom_most_collision = collision_points[3];
					registry.collisions.emplace_with_duplicates(entity_j, entity_i);
				}
			}
		}
	}
}