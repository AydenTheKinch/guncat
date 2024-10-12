#include "world_init.hpp"
#include "tiny_ecs_registry.hpp"

Entity createPlayer(RenderSystem* renderer, vec2 pos)
{
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	// Setting initial motion values
	Motion& motion = registry.motions.emplace(entity);
	motion.position = pos;
	motion.angle = 0.f;
	motion.velocity = { 0.f, 0.f };
	motion.scale = vec2({PLAYER_BB_WIDTH, PLAYER_BB_HEIGHT});

	// adding gravity to player
	registry.gravities.emplace(entity);

	// create an empty Player component for our character
	registry.players.emplace(entity);
	registry.renderRequests.insert(
		entity,
		{
			TEXTURE_ASSET_ID::CAT, 
			EFFECT_ASSET_ID::TEXTURED,
			GEOMETRY_BUFFER_ID::SPRITE });

	return entity;
}

Entity createFish(RenderSystem* renderer, vec2 position)
{
	// Reserve en entity
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	// Initialize the position, scale, and physics components
	auto& motion = registry.motions.emplace(entity);
	motion.angle = 0.f;
	motion.velocity = { 0, 50 };
	motion.position = position;

	// Setting initial values, scale is negative to make it face the opposite way
	motion.scale = vec2({ -PLAYER_BB_WIDTH, PLAYER_BB_HEIGHT });

	// Create an (empty) Bug component to be able to refer to all bug
	registry.eatables.emplace(entity);
	registry.renderRequests.insert(
		entity,
		{
			TEXTURE_ASSET_ID::CAT,
			EFFECT_ASSET_ID::TEXTURED,
			GEOMETRY_BUFFER_ID::SPRITE
		});

	return entity;
}

// TODO: maybe overload this later to create moving floors with velocity param.
Entity createFloor(RenderSystem* renderer, vec2 position)
{
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object (the value is stored in the resource cache)
	Mesh& mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	// Add floor
	registry.floors.emplace(entity);

	// Initialize the motion
	// Should floors have motion? Actually could be nice for moving platforms and stuff.
	auto& motion = registry.motions.emplace(entity);
	motion.angle = 0.f;
	motion.velocity = { 0, 0 };
	motion.position = position;
	


	motion.scale = vec2({ FLOOR_BB_WIDTH, FLOOR_BB_HEIGHT });


	// create an empty Eel component to be able to refer to all eels
	//registry.deadlys.emplace(entity);
	registry.renderRequests.insert(
		entity,
		{
			TEXTURE_ASSET_ID::FLOOR,
			EFFECT_ASSET_ID::TEXTURED,
			GEOMETRY_BUFFER_ID::SPRITE
		});

	return entity;
}

// TODO: maybe overload this later to create moving floors with velocity param.
Entity createCeiling(RenderSystem *renderer, vec2 position)
{
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object (the value is stored in the resource cache)
	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	// Add floor
	registry.ceilings.emplace(entity);

	// Initialize the motion
	// Should floors have motion? Actually could be nice for moving platforms and stuff.
	auto &motion = registry.motions.emplace(entity);
	motion.angle = 0.f;
	motion.velocity = {0, 0};
	motion.position = position;


	motion.scale = vec2({FLOOR_BB_WIDTH, FLOOR_BB_HEIGHT});

	// create an empty Eel component to be able to refer to all eels
	// registry.deadlys.emplace(entity);
	registry.renderRequests.insert(entity,
								   {TEXTURE_ASSET_ID::FLOOR, EFFECT_ASSET_ID::TEXTURED, GEOMETRY_BUFFER_ID::SPRITE});

	return entity;
}

Entity createWall(RenderSystem *renderer, vec2 position)
{
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object (the value is stored in the resource cache)
	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	// Add wall
	registry.walls.emplace(entity);

	// Initialize the motion
	auto &motion = registry.motions.emplace(entity);
	motion.angle = 0.f;
	motion.velocity = {0, 0};
	motion.position = position;


	motion.scale = vec2({WALL_BB_WIDTH, WALL_BB_HEIGHT});

	// create an empty Eel component to be able to refer to all eels
	// registry.deadlys.emplace(entity);
	registry.renderRequests.insert(entity,
								   {TEXTURE_ASSET_ID::WALL, EFFECT_ASSET_ID::TEXTURED, GEOMETRY_BUFFER_ID::SPRITE});

	return entity;
}


Entity createCrosshair()
{ 
	// TODO: add render stuff

	auto entity = Entity();
	auto& crosshair = registry.crosshairs.emplace(entity);

	return entity;
}

Entity createWeapon(RenderSystem *renderer, vec2 pos, float damage, float rate_of_fire, float recoil, int magazine_capacity, float reload_time)
{
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	Motion &motion = registry.motions.emplace(entity);
	motion.position = pos;
	motion.angle = 0.f;
	motion.scale = vec2{WEAPON_BB_WIDTH, WEAPON_BB_HEIGHT};

	auto &weapon = registry.weapons.emplace(entity);
	weapon.damage = damage;
	weapon.rate_of_fire = rate_of_fire;
	weapon.recoil = recoil;
	weapon.magazine_capactity = magazine_capacity;
	weapon.reload_time_ms = reload_time;
	weapon.reload_timer = reload_time;
	weapon.round_count = magazine_capacity;

	registry.renderRequests.insert(
		entity, {TEXTURE_ASSET_ID::WEAPON, EFFECT_ASSET_ID::TEXTURED, GEOMETRY_BUFFER_ID::SPRITE});

	return entity;
}

Entity createEnemyFlyer(RenderSystem *renderer, vec2 pos, vec2 left_point, vec2 right_point)
{ 
	auto entity = Entity();

	// Store a reference to the potentially re-used mesh object
	Mesh &mesh = renderer->getMesh(GEOMETRY_BUFFER_ID::SPRITE);
	registry.meshPtrs.emplace(entity, &mesh);

	// Setting initial motion values
	Motion &motion = registry.motions.emplace(entity);
	motion.position = pos;
	motion.angle = 0.f;
	motion.velocity = {100.f, 0.f};
	motion.scale = vec2({ ENEMY_FLYER_BB_WIDTH, ENEMY_FLYER_BB_HEIGHT });

	// TODO: add constructor to component to pass args in during emplace to reduce writes
	PatrolBox &patrolBox = registry.patrolBoxes.emplace(entity);
	patrolBox.top_left_point = left_point;
	patrolBox.bottom_right_point = right_point;
	patrolBox.patrol_line = {0, pos.y};

	// create an empty Player component for our character
	registry.deadlys.emplace(entity);
	registry.enemies.emplace(entity);
	registry.renderRequests.insert(entity,
								   {TEXTURE_ASSET_ID::ENEMY_FLYER, EFFECT_ASSET_ID::TEXTURED, GEOMETRY_BUFFER_ID::SPRITE});

	return entity;
}

//Entity createLine(vec2 position, vec2 scale)
//{
//	Entity entity = Entity();
//
//	// Store a reference to the potentially re-used mesh object (the value is stored in the resource cache)
//	registry.renderRequests.insert(
//		entity, {
//			TEXTURE_ASSET_ID::TEXTURE_COUNT,
//			EFFECT_ASSET_ID::EGG,
//			GEOMETRY_BUFFER_ID::DEBUG_LINE
//		});
//
//	// Create motion
//	Motion& motion = registry.motions.emplace(entity);
//	motion.angle = 0.f;
//	motion.velocity = { 0, 0 };
//	motion.position = position;
//	motion.scale = scale;
//
//	registry.debugComponents.emplace(entity);
//	return entity;
//}

//Entity createEgg(vec2 pos, vec2 size)
//{
//	auto entity = Entity();
//
//	// Setting initial motion values
//	Motion& motion = registry.motions.emplace(entity);
//	motion.position = pos;
//	motion.angle = 0.f;
//	motion.velocity = { 0.f, 0.f };
//	motion.scale = size;
//
//	// create an empty component for our eggs
//	registry.deadlys.emplace(entity);
//	registry.renderRequests.insert(
//		entity, {
//			TEXTURE_ASSET_ID::TEXTURE_COUNT, // TEXTURE_COUNT indicates that no txture is needed
//			EFFECT_ASSET_ID::EGG,
//			GEOMETRY_BUFFER_ID::EGG
//		});
//
//	return entity;
//}