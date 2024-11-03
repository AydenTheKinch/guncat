// internal
#include "ai_system.hpp"
#include <glm/glm.hpp>

#include <functional>

// return -1, 1, or 0
float getSign(float x) { return static_cast<float>((x > 0) - (x < 0)); }

// checks if need to switch direction of patrol movement because too close to patrol box bounds on x-axis
bool atXPatrolBounds(Motion &motion, PatrolBox &patrolBox)
{
	return ((motion.position.x - abs(motion.scale.x) / 2.f) < patrolBox.top_left_point.x && motion.velocity.x < 0) ||
		((motion.position.x + abs(motion.scale.x) / 2.f) > patrolBox.bottom_right_point.x && motion.velocity.x > 0);
}

// reposition enemy entity to be at bound
void stayInPatrolBounds(Motion &motion, PatrolBox &patrolBox)
{
	// at left bound
	float left_bound = motion.position.x - abs(motion.scale.x) / 2.f;
	float right_bound = motion.position.x + abs(motion.scale.x) / 2.f;
	if (left_bound < patrolBox.top_left_point.x && motion.velocity.x < 0)
	{
		motion.position.x = patrolBox.top_left_point.x + abs(motion.scale.x) / 2.f;
	}
	else if (right_bound > patrolBox.bottom_right_point.x && motion.velocity.x > 0)
	{
		motion.position.x = patrolBox.bottom_right_point.x - abs(motion.scale.x) / 2.f;
	}
}

void turn(Motion &motion)
{
	motion.velocity.x *= -1;
	motion.scale.x = abs(motion.scale.x) * getSign(motion.velocity.x); // match direction of velocity
}

Entity spawnSlimeBullet(vec2 pos, vec2 velocity, int damage)
{
	auto slime = Entity();

	Motion &motion = registry.motions.emplace(slime,
		Motion{pos, atan2(velocity.y, velocity.x), velocity, {53, 53}});
	
	registry.deadlys.emplace(slime, Deadly{1});
	registry.enemyBullets.emplace(slime);
	registry.healths.emplace(slime, Health{1});
	registry.renderRequests.insert(
		slime, {TEXTURE_ASSET_ID::ENEMY_BULLET, EFFECT_ASSET_ID::TEXTURED, GEOMETRY_BUFFER_ID::SPRITE});

	return slime;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////// decorator nodes //////////////////////////////////////////////

// AABB collision detection
// TODO: maybe clean up to merge with physics_system
// check player is in patrolBox
bool condition_playerDetected(float elapsed_s, Entity &enemy, Entity &player)
{
	(void)elapsed_s;

	Motion &player_motion = registry.motions.get(player);
	PatrolBox &enemy_patrolBox = registry.patrolBoxes.get(enemy);

	// get player collision box represented as two points: top left and bottom right
	vec2 player_top_left = {player_motion.position.x - abs(player_motion.scale.x) / 2.f,
							player_motion.position.y - abs(player_motion.scale.y) / 2.f};
	vec2 player_bottom_right = {player_motion.position.x + abs(player_motion.scale.x) / 2.f,
								player_motion.position.y + abs(player_motion.scale.y) / 2.f};

	bool collision_x = (player_bottom_right.x >= enemy_patrolBox.top_left_point.x) &&
						(player_top_left.x <= enemy_patrolBox.bottom_right_point.x);
	bool collision_y = (player_bottom_right.y >= enemy_patrolBox.top_left_point.y) &&
						(player_top_left.y <= enemy_patrolBox.bottom_right_point.y);

	bool detected = collision_x && collision_y;
	if (!detected)
	{
		registry.enemies.get(enemy).track_player = false;
	}

	return detected;
}

// check if enough health to attack
bool condition_attackHealth(float elapsed_s, Entity &enemy, Entity &player)
{
	(void)elapsed_s;
	(void)player;

	return registry.healths.get(enemy).health >= ATTACK_HEALTH_THRESHOLD;
}

// check if player is in view of enemy
bool condition_playerSeen(float elapsed_s, Entity &enemy, Entity &player)
{
	(void)elapsed_s;
	
	Motion &enemy_motion = registry.motions.get(enemy);
	Motion &player_motion = registry.motions.get(player);
	bool &track_player = registry.enemies.get(enemy).track_player;

	float player_direction = getSign(player_motion.position.x - enemy_motion.position.x);

	if (track_player) // locked in to tracking player
	{
		enemy_motion.scale.x = player_direction * abs(enemy_motion.scale.x);
		return true;
	}

	// seen player if direction to player is same sign as scale.x direction
	track_player = player_direction * enemy_motion.scale.x >= 0;
	return track_player;
}

// check if player y-axis is close enough to collide with by moving on x-axis
// also check x-axis to see if acceleration distance to collide is reasonable
bool condition_collisionRange(float elapsed_s, Entity &enemy, Entity &player)
{
	(void)elapsed_s;

	Motion &enemy_motion = registry.motions.get(enemy);
	Motion &player_motion = registry.motions.get(player);

	vec2 player_distance = player_motion.position - enemy_motion.position;

	return (abs(player_distance.x) < ENEMY_COLLISION_RANGE.x && 
			abs(player_distance.y) < ENEMY_COLLISION_RANGE.y);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////// leaf nodes /////////////////////////////////////////////////

///////////////////////////////////////////// patrol subtree ////////////////////////////////////////////

// set velocity to partrol speed to move at constant speed (actual movement handled in physics system)
BT_STATUS action_move(float elapsed_s, Entity& enemy, Entity& player)
{
	(void)elapsed_s;
	(void)player;
	
	Motion &enemy_motion = registry.motions.get(enemy);
	float direction = getSign(enemy_motion.scale.x);

	enemy_motion.velocity.x = (PATROL_SPEED * direction) + (PATROL_SPEED * !(direction));

	return BT_STATUS::SUCCESS;
}

// turn if at patrol bounds
BT_STATUS action_turnAtPatrolBounds(float elapsed_s, Entity &enemy, Entity &player) 
{
	(void)elapsed_s;
	(void)player;
	
	Motion &enemy_motion = registry.motions.get(enemy);
	PatrolBox &enemy_patrolBox = registry.patrolBoxes.get(enemy);
	if (atXPatrolBounds(enemy_motion, enemy_patrolBox))
	{
		turn(enemy_motion);
		stayInPatrolBounds(enemy_motion, enemy_patrolBox);
	}
	return BT_STATUS::SUCCESS;
}

// checks timer, if past wait period, random chance to switch direction
BT_STATUS action_randomTurnTimer(float elapsed_s, Entity &enemy, Entity &player)
{ 
	(void)player;
	
	float &turn_timer = registry.enemies.get(enemy).turn_timer_s;

	turn_timer += elapsed_s;
	if (turn_timer < PATROL_TURN_WAIT)
	{
		return BT_STATUS::SUCCESS;
	}

	if (random_int(0, 10) > 6) // hardcoded turn chance
	{
		turn(registry.motions.get(enemy));
	}
	turn_timer = 0;
	return BT_STATUS::SUCCESS;
}

//////////////////////////////////////////// attack/retreat subtree ////////////////////////////////////////////

// move away from player as far a possible in patrol box
// logic still dumb - enemy stops when stuck at farthest point directly away from player
BT_STATUS action_retreat(float elapsed_s, Entity &enemy, Entity &player)
{
	(void)elapsed_s;

	Motion &enemy_motion = registry.motions.get(enemy);
	PatrolBox &enemy_patrolBox = registry.patrolBoxes.get(enemy);
	Motion &player_motion = registry.motions.get(player);

	float patrol_x_midpoint =
		(enemy_patrolBox.bottom_right_point.x - enemy_patrolBox.top_left_point.x) / 2 + enemy_patrolBox.top_left_point.x;

	// retreat away from player
	float retreat_direction = getSign(enemy_motion.position.x - player_motion.position.x);

	// check if already at furthest possible location (ie. at patrol bound)
	float leftbound = enemy_motion.position.x - abs(enemy_motion.scale.x) / 2;
	float rightbound = enemy_motion.position.x + abs(enemy_motion.scale.x) / 2;
	if ((leftbound <= enemy_patrolBox.top_left_point.x) ||
		(rightbound >= enemy_patrolBox.bottom_right_point.x) &&
		 retreat_direction != 0)
	{
		if ((retreat_direction < 0 && enemy_motion.position.x < patrol_x_midpoint) || // check if at left bound
		(retreat_direction > 0 && enemy_motion.position.x > patrol_x_midpoint)) // check if at right bound
		{
			stayInPatrolBounds(enemy_motion, enemy_patrolBox);
			enemy_motion.velocity.x = 0.f; // stop, cannot retreat more
			enemy_motion.scale.x = abs(enemy_motion.scale.x) * -retreat_direction; // face the doom
			return BT_STATUS::FAILURE;
		}
	}

	if (retreat_direction == 0) // player directly above or below
	{
		// go towards farthest away bound
		retreat_direction = enemy_motion.position.x <= patrol_x_midpoint ? 1.f : -1.f;
	}

	enemy_motion.scale.x = abs(enemy_motion.scale.x) * -retreat_direction; // face player while retreating

	float current_x_velocity = retreat_direction * (abs(enemy_motion.velocity.x) + PATROL_SPEED * (enemy_motion.velocity.x == 0)); 

	// Calculate target velocity in the x direction
	float target_x_velocity = retreat_direction * ENEMY_MAX_SPEED;

	// lerp to gradually accelerate to target retreat velocity
	enemy_motion.velocity.x = mix(current_x_velocity, target_x_velocity, ENEMY_ACCELERATION * elapsed_s);

	return BT_STATUS::SUCCESS;
}

BT_STATUS action_approachPlayer(float elapsed_s, Entity &enemy, Entity &player)
{
	(void)elapsed_s;
	
	Motion &enemy_motion = registry.motions.get(enemy);
	PatrolBox &enemy_patrolBox = registry.patrolBoxes.get(enemy);
	Motion &player_motion = registry.motions.get(player);

	float direction = getSign(enemy_motion.scale.x); // should already be facing player
	float distance = abs(player_motion.position.x - enemy_motion.position.x);

	// approach player and pace around
	if (distance >= ENEMY_SAFETY_DISTANCE + ENEMY_PACE_DISTANCE)
	{
		enemy_motion.velocity.x = direction * PATROL_SPEED;
	}
	else if (distance < ENEMY_SAFETY_DISTANCE) // too close, back up, but still facing player
	{
		enemy_motion.velocity.x = -direction * PATROL_SPEED; 
	}

	stayInPatrolBounds(enemy_motion, enemy_patrolBox);

	return BT_STATUS::SUCCESS;
}

BT_STATUS action_collide(float elapsed_s, Entity &enemy, Entity &player)
{
	(void)player;

	Motion &enemy_motion = registry.motions.get(enemy);

	float direction = getSign(enemy_motion.scale.x); // should already be facing player

	// handle case when velocity is zero
	float current_x_velocity = direction * (abs(enemy_motion.velocity.x) + PATROL_SPEED * (enemy_motion.velocity.x == 0)); 
	float target_x_velocity = direction * ENEMY_MAX_SPEED; 

	// lerp to accelerate towards player to collide
	enemy_motion.velocity.x = glm::mix(current_x_velocity, target_x_velocity, ENEMY_ACCELERATION * elapsed_s);
	
	return BT_STATUS::SUCCESS;
}

BT_STATUS action_shoot(float elapsed_s, Entity &enemy, Entity &player)
{
	float &timer = registry.enemies.get(enemy).shoot_timer_s;

	timer += elapsed_s;
	if (timer < SLIME_SHOOT_COOLDOWN)
	{
		return BT_STATUS::FAILURE;
	}

	Motion &enemy_motion = registry.motions.get(enemy);
	Motion &player_motion = registry.motions.get(player);

	vec2 direction = normalize(player_motion.position - enemy_motion.position);
	spawnSlimeBullet(enemy_motion.position, direction * SLIME_BULLET_SPEED, 1);
	timer = 0.f;

	return BT_STATUS::SUCCESS;
}

void AISystem::createBT() 
{
	////// create patrol subtree
	
	// patrol subtree - move leaf
	std::shared_ptr<BTNode> move_action = std::make_shared<ActionNode>(action_move);
	// patrol subtree - random turn timer leaf
	std::shared_ptr<BTNode> random_turn_action = std::make_shared<ActionNode>(action_randomTurnTimer);
	// patrol subtree - turn at bounds leaf
	std::shared_ptr<BTNode> turn_action = std::make_shared<ActionNode>(action_turnAtPatrolBounds);
	// patrol subtree root
	std::shared_ptr<BTNode> patrol_sequence = std::make_shared<SequenceNode>(move_action, random_turn_action, turn_action);


	////// create player detected subtree
	
	// create retreat sub-subtree
	// retreat sub-subtree - retreat leaf
	std::shared_ptr<BTNode> retreat_action = std::make_shared<ActionNode>(action_retreat);
	// retreat sub-subtree - shoot leaf
	std::shared_ptr<BTNode> shoot_action = std::make_shared<ActionNode>(action_shoot);
	// retreat sub-subtree root - retreat selector
	std::shared_ptr<BTNode> retreat_selector = std::make_shared<SelectorNode>(retreat_action, shoot_action);

	// attack-collide: sub-sub-subtree - collide with player leaf
	std::shared_ptr<BTNode> collide_action = std::make_shared<ActionNode>(action_collide);
	// attack-collide: sub-sub-subtree root - player in collision range condition
	std::shared_ptr<BTNode> collision_condition = std::make_shared<ConditionNode>(collide_action, condition_collisionRange);

	// attack-shoot: sub-sub-subtree - approach player leaf
	std::shared_ptr<BTNode> approach_player_action = std::make_shared<ActionNode>(action_approachPlayer);
	// attack-shoot: sub-sub-subtree root - approach player and shoot sequence
	std::shared_ptr<BTNode> shoot_sequence = std::make_shared<SequenceNode>(approach_player_action, shoot_action);

	// attack sub-subtree - collide or shoot selector
	std::shared_ptr<BTNode> collide_or_shoot_selector = std::make_shared<SelectorNode>(collision_condition, shoot_sequence);
	// attack sub-subtree root - health is enough to attack condition
	std::shared_ptr<BTNode> attack_health_condition = std::make_shared<ConditionNode>(collide_or_shoot_selector, condition_attackHealth);


	////// link subtree roots to tree root

	// attack or retreat selector
	std::shared_ptr<BTNode> attack_retreat_selector = std::make_shared<SelectorNode>(attack_health_condition, retreat_selector);
	// player seen condition
	std::shared_ptr<BTNode> player_seen_condition = std::make_shared<ConditionNode>(attack_retreat_selector, condition_playerSeen);
	// player detected condition
	std::shared_ptr<BTNode> player_detected_condition = std::make_shared<ConditionNode>(player_seen_condition, condition_playerDetected);
	// root selector
	root_node = std::make_shared<SelectorNode>(player_detected_condition, patrol_sequence);
}

// run for every enemy entity
void AISystem::traverseBT(float elapsed_s, Entity &enemy, Entity &player)
{
	root_node->tick(elapsed_s, enemy, player);
}


void AISystem::step(float elapsed_ms)
{
	float elapsed_s = elapsed_ms / 1000;
	
	// get player entity to determine enemy state
	assert(registry.players.entities.size() == 1); // assume only one player exists
	Entity player = registry.players.entities.front();
	
	for (Entity enemy : registry.enemies.entities)
	{		
		traverseBT(elapsed_s, enemy, player);
	}
}