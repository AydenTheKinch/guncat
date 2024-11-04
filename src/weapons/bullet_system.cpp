#include "weapons/bullet_system.hpp"
#include "engine/tiny_ecs_registry.hpp"

TEXTURE_ASSET_ID BulletSystem::bullet_texture_mapping[static_cast<size_t>(BulletType::BULLET_LIST_COUNT)];
BulletSystem bullet_system;



Entity BulletSystem::spawn_bullet(BulletType type, float speed, unsigned int damage)
{
	Entity bullet = Entity();

	registry.bullets.emplace(bullet, Bullet{ type, speed, damage });
	registry.renderRequests.emplace(bullet, RenderRequest{bullet_texture_mapping[static_cast<size_t>(type)], EFFECT_ASSET_ID::TEXTURED, GEOMETRY_BUFFER_ID::SPRITE});

	vec2 unit_vector = registry.crosshairs.components[0].direction;
	const Motion &weapon_motion = registry.motions.get(registry.weapons.entities[0]); //assumption is only 1 weapon for now

	// assume one player
	Motion &player_motion = registry.motions.get(registry.players.entities[0]);
	vec2 velocity = player_motion.velocity;

	float bullet_component = dot(velocity, unit_vector);
	if (bullet_component < 0)
	{
		bullet_component = 0;
	}

	// each weapon in the future should have this as an attribute for x and y/make the barrel align wih the center for ease of calculation with no need of offset
	float weapon_x_offset = 9.f;
	float weapon_y_offset = -9.f;

	Motion &motion = registry.motions.emplace(bullet,
		Motion{
			vec2{
				weapon_motion.position.x + weapon_motion.scale.x/2 * unit_vector.x + weapon_x_offset * unit_vector.y,
				 weapon_motion.position.y + (weapon_motion.scale.x/2) * unit_vector.y + weapon_y_offset * unit_vector.x
			},
			atan2(unit_vector.y, unit_vector.x),
			unit_vector * (speed + bullet_component),
			{20, 20}
		});

	return bullet;
}

