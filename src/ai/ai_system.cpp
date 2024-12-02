// internal
#include "ai_system.hpp"
#include "world/world_init.hpp"

#include <glm/glm.hpp>
#include <functional>

// return -1, 1, or 0
float getSign(float x) { return static_cast<float>((x > 0) - (x < 0)); }

vec2 getRandomNormalizedDirection()
{
	int x = 0;
	int y = 0;
	while (x == 0 || y == 0)
	{
		x = random_int(-10, 10); // static_cast<float>(std::rand()) / RAND_MAX * 2.0f - 1.0f;
		y = random_int(-10, 10); // static_cast<float>(std::rand()) / RAND_MAX * 2.0f - 1.0f;
	}
	vec2 random_direction = {x, y};

	// Normalize the vector to ensure it has a length of 1
	return glm::normalize(random_direction);
}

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
	//registry.enemies.emplace(slime, Enemy{ENEMY_TYPE::BULLET});
	registry.enemyBullets.emplace(slime);
	registry.healths.emplace(slime, Health{1});
	registry.renderRequests.insert(
		slime, {TEXTURE_ASSET_ID::ENEMY_BULLET, EFFECT_ASSET_ID::TEXTURED, GEOMETRY_BUFFER_ID::SPRITE});

	return slime;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////// decorator nodes //////////////////////////////////////////////

// AABB collision detection
// check player is in patrolBox
bool condition_playerDetected(float elapsed_s, Entity &enemy, Entity &player)
{
	(void)elapsed_s;
	if (registry.deathTimers.has(enemy))
	{
		// player is not detected if dying
		return false;
	}
	else if (registry.chargerEnemies.has(enemy))
	{
		// charger defaults to idle animation
		registry.animations.get(enemy).type = IDLE;
	}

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
	
	// if charger enemy, use attack animation
	if (registry.chargerEnemies.has(enemy))
	{
		registry.animations.get(enemy).type = ATTACK;
	}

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

// these pointers are used for full program lifetime; OS will clean them up at program end
void AISystem::createFlyerBT() 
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
	flyer_root_node = std::make_shared<SelectorNode>(player_detected_condition, patrol_sequence);
}

// these pointers are used for full program lifetime; OS will clean them up at program end
void AISystem::createChargerBT()
{
	////// create patrol subtree
	// patrol subtree - move leaf
	std::shared_ptr<BTNode> move_action = std::make_shared<ActionNode>(action_move);
	// patrol subtree - random turn timer leaf
	std::shared_ptr<BTNode> random_turn_action = std::make_shared<ActionNode>(action_randomTurnTimer);
	// patrol subtree - turn at bounds leaf
	std::shared_ptr<BTNode> turn_action = std::make_shared<ActionNode>(action_turnAtPatrolBounds);
	// patrol subtree root
	std::shared_ptr<BTNode> patrol_sequence =
		std::make_shared<SequenceNode>(move_action, random_turn_action, turn_action);

	////// create player detected subtree
	// attack-collide: collide with player leaf
	std::shared_ptr<BTNode> collide_action = std::make_shared<ActionNode>(action_collide);
	// player seen condition
	std::shared_ptr<BTNode> player_seen_condition =
		std::make_shared<ConditionNode>(collide_action, condition_playerSeen);
	// player detected condition
	std::shared_ptr<BTNode> player_detected_condition =
		std::make_shared<ConditionNode>(player_seen_condition, condition_playerDetected);

	// root selector
	charger_root_node = std::make_shared<SelectorNode>(player_detected_condition, patrol_sequence);
}

// run for every normal flyer enemy entity
void AISystem::traverseFlyerBT(float elapsed_s, Entity &enemy, Entity &player)
{
	flyer_root_node->tick(elapsed_s, enemy, player);
}

// run for every charger enemy entity
void AISystem::traverseChargerBT(float elapsed_s, Entity &enemy, Entity &player)
{
	charger_root_node->tick(elapsed_s, enemy, player);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////// BOID ////////////////////////////////////////////////////

vec2 compute_flock_force(Entity boid, vec2 &boid_position, vec2 &boid_velocity)
{
	vec2 separation_force(0.0f);
	vec2 alignment_force(0.0f);
	vec2 cohesion_force(0.0f);
	int neighbor_count = 0;

	for (Entity other : registry.boidEnemies.entities)
	{
		if (boid == other)
			continue;

		vec2 other_position = registry.motions.get(other).position;
		vec2 other_velocity = registry.motions.get(other).velocity;

		float distance = length(other_position - boid_position);

		if (distance < SEPARATION_RADIUS || distance < ALIGNMENT_RADIUS || distance < COHESION_RADIUS)
		{
			// separation: move away from neighbors that are too close
			if (distance != 0.f && distance < SEPARATION_RADIUS)
			{
				separation_force += (boid_position - other_position) / distance;
			}

			// alignment: match velocity of neighbors
			if (distance < ALIGNMENT_RADIUS)
			{
				alignment_force += other_velocity;
			}

			// cohesion: move toward the average position of neighbors
			if (distance < COHESION_RADIUS)
			{
				cohesion_force += other_position;
			}

			neighbor_count++;
		}
	}

	// get averages
	if (neighbor_count > 0)
	{
		alignment_force /= static_cast<float>(neighbor_count);
		if (length(alignment_force - boid_velocity) != 0.f)
		{
			alignment_force = glm::normalize(alignment_force - boid_velocity);
		}
		else
		{
			alignment_force = getRandomNormalizedDirection();
		}

		cohesion_force /= static_cast<float>(neighbor_count);
		if (length(cohesion_force - boid_position) != 0.f)
		{
			cohesion_force = glm::normalize(cohesion_force - boid_position);
		}
		else
		{
			cohesion_force = getRandomNormalizedDirection();
		}
	}

	// normalize separation force
	if (length(separation_force) == 0.f)
	{
		separation_force = getRandomNormalizedDirection();
	}
	else
	{
		separation_force = normalize(separation_force);
	}

	return separation_force * SEPARATION_WEIGHT + alignment_force * ALIGNMENT_WEIGHT + cohesion_force * COHESION_WEIGHT;
}


vec2 compute_swarm_force(const vec2 &boid_position, const vec2 &target_position, float time)
{
	vec2 to_target = target_position - boid_position;
	float distance = length(to_target);
	vec2 normalized_to_target = normalize(to_target);

	vec2 swarm_force(0.0f);

	if (distance > SWARM_RADIUS)
	{
		// move closer to the target
		swarm_force = normalized_to_target;
	}
	else if (distance < MIN_SWARM_DISTANCE)
	{
		// move away slightly to maintain safety distance
		swarm_force = -normalized_to_target;
	}
	else
	{
		// random direction
		swarm_force = getRandomNormalizedDirection();
	}

	return swarm_force;
}

vec2 compute_edge_avoidance_force(const glm::vec2 &boid_position, const PatrolBox &patrol_box)
{
	vec2 force(0.0f);

	if (boid_position.x < patrol_box.top_left_point.x + EDGE_BUFFER)
		force.x += 1.0f;
	else if (boid_position.x > patrol_box.bottom_right_point.x - EDGE_BUFFER)
		force.x -= 1.0f;

	if (boid_position.y < patrol_box.top_left_point.y + EDGE_BUFFER)
		force.y += 1.0f;
	else if (boid_position.y > patrol_box.bottom_right_point.y - EDGE_BUFFER)
		force.y -= 1.0f;

	if (length(force) == 0)
	{
		return force;
	}
	else
	{
		return normalize(force);
	}
}

void limit_velocity(vec2 &velocity)
{
	float speed = length(velocity);
	if (speed > MAX_BOID_SPEED)
	{
		velocity = glm::normalize(velocity) * MAX_BOID_SPEED;
	}
}

void boidUpdate(float elapsed_s, Entity boid, Entity player, vec2 target_position)
{
	auto &boid_position = registry.motions.get(boid).position;
	vec2 &boid_velocity = registry.motions.get(boid).velocity;
	auto &patrol_box = registry.patrolBoxes.get(boid); // Assuming you have patrol boxes defined.
	vec2 &boid_scale = registry.motions.get(boid).scale;
	bool player_detected = condition_playerDetected(elapsed_s, boid, player);

	// flocking behavior
	vec2 flocking_force = compute_flock_force(boid, boid_position, boid_velocity);

	// swarm target behavior
	vec2 swarm_force(0.f);
	if (player_detected)
	{
		swarm_force = compute_swarm_force(boid_position, target_position, elapsed_s);
	}

	// patrol box edge avoidance
	vec2 edge_avoidance_force = compute_edge_avoidance_force(boid_position, patrol_box);

	// random jitter
	vec2 jitter = getRandomNormalizedDirection();

	// combine forces
	vec2 new_velocity = boid_velocity + flocking_force + swarm_force * SWARM_FORCE_WEIGHT +
		edge_avoidance_force * EDGE_AVOIDANCE_WEIGHT + jitter * JITTER_WEIGHT;

	limit_velocity(new_velocity);
	boid_velocity = new_velocity;
	
	vec2 &player_position = registry.motions.get(player).position;

	if (player_detected)
	{
		// shoot at player
		float &shoot_timer = registry.enemies.get(boid).shoot_timer_s;
		shoot_timer += elapsed_s;
		if (registry.enemyBullets.entities.size() < MAX_BOID_COUNT && shoot_timer > BOID_SLIME_SHOOT_COOLDOWN)
		{
			vec2 direction = normalize(player_position - boid_position);
			spawnSlimeBullet(boid_position, direction * SLIME_BULLET_SPEED, 1);
			shoot_timer = 0.f;
		}
	}

	// set facing direction of boid
	if (player_detected && getSign(player_position.x - boid_position.x) != 0)
	{
		// face player
		boid_scale.x = getSign(player_position.x - boid_position.x) * abs(boid_scale.x);
	}
	else if (boid_velocity.x != 0)
	{
		// just face direction of movement
		boid_scale.x = getSign(boid_velocity.x) * abs(boid_scale.x);
	}
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////// BOSS ////////////////////////////////////////////////////

void updateBoss(float elapsed_s, Entity &boss, Entity &player, bool &defense_mode) 
{
	BossEnemy &boss_component = registry.bossEnemies.get(boss);
	Motion &boss_motion = registry.motions.get(boss);
	Motion &player_motion = registry.motions.get(player);
	
	// spawn boids
	float &boid_spawn_timer = boss_component.boid_spawn_timer_s;
	boid_spawn_timer += elapsed_s;
	if (registry.boidEnemies.entities.size() < MAX_BOID_COUNT && boid_spawn_timer > BOSS_BOID_SPAWN_COOLDOWN)
	{
		// spawn boid using same patrol box as boss
		PatrolBox &boss_patrolBox = registry.patrolBoxes.get(boss);
		createEnemyBoid(boss_motion.position, boss_patrolBox.top_left_point, boss_patrolBox.bottom_right_point);
		boid_spawn_timer = 0.f;
	}
	else
	{
		// vertical jump when not spawning boids
		bool is_jumping = abs(boss_motion.velocity.y) != 0.f;
		if (!is_jumping)
		{
			float &jump_timer = boss_component.jump_timer_s;
			jump_timer += elapsed_s;

			// jump only if player is in reach
			bool can_reach = true;
			float vertical_difference = player_motion.position.y - boss_motion.position.y;
			if (vertical_difference > 0 || abs(vertical_difference) > 460.f + ENEMY_BOSS_BB_HEIGHT / 2 + PLAYER_BB_HEIGHT / 2)
			{
				can_reach = false;
			}
			float horizontal_difference = abs(player_motion.position.x - boss_motion.position.x);
			if (horizontal_difference > (ENEMY_BOSS_BB_WIDTH / 2 + PLAYER_BB_WIDTH / 2))
			{
				can_reach = false;
			}

			if (jump_timer > BOSS_JUMP_COOLDOWN && can_reach)
			{
				// jump
				boss_motion.velocity.y = -600.f; // jump strenth set to 100 for now
				jump_timer = 0.f;
				registry.animations.get(boss).type = JUMP;
			}
		}
		else
		{
			boss_motion.velocity.y += 400.f * elapsed_s;

			/*if (abs(boss_motion.velocity.y) < 10.f && boss_motion.velocity.y < 0)
			{
				std::cout << "jump peak: " << boss_motion.position.y << std::endl; // ~460px currently
			}*/

			// check if landed by comparing current position with spawn position
			if (boss_motion.velocity.y > 0 && (length(boss_component.spawn_origin - boss_motion.position) < 10.f ||
				boss_motion.position.y > boss_component.spawn_origin.y))
			{
				// landed, stop jump movement
				boss_motion.velocity.y = 0.f;
				boss_motion.position = boss_component.spawn_origin;
				registry.animations.get(boss).type = IDLE;
			}
		}
	}

	// defense if player's health is greater than boss's, or boss is about to die
	int &boss_health = registry.healths.get(boss).health;
	int &player_health = registry.healths.get(player).health;
	if (boss_health < player_health || boss_health == 1)
	{
		defense_mode = true;
	}
}

void AISystem::step(float elapsed_ms)
{
	float elapsed_s = elapsed_ms / 1000;
	frame_count++;
	
	// get player entity to determine enemy state
	assert(registry.players.entities.size() == 1); // assume only one player exists
	Entity player = registry.players.entities.front();
	vec2 &player_position = registry.motions.get(player).position;

	//////////////////// FLYER /////////////////////
	// normal flyer enemies use BT
	for (Entity flyer : registry.flyerEnemies.entities)
	{
		Motion &flyer_motion = registry.motions.get(flyer);
		if (distance(player_position, flyer_motion.position) > PLAYER_RADIUS)
		{
			// set velocity to zero if skipping BT tick to prevent flyer from going out of patrol box
			flyer_motion.velocity = {0.f, 0.f};
			continue;
		}
		traverseFlyerBT(elapsed_s, flyer, player);

	}

	//////////////////// CHARGER /////////////////////
	// charger enemies use BT
	for (Entity charger : registry.chargerEnemies.entities)
	{
		Motion &charger_motion = registry.motions.get(charger);
		if (distance(player_position, charger_motion.position) > PLAYER_RADIUS)
		{
			// set velocity to zero if skipping BT tick to prevent flyer from going out of patrol box
			charger_motion.velocity = {0.f, 0.f};
			continue;
		}
		traverseChargerBT(elapsed_s, charger, player);
	}

	//////////////////// BOSS /////////////////////
	// get boss if it exists (assume only one boss for now)
	bool boss_exists = false;
	bool defense_mode = false;
	vec2 boss_position(0.f);
	if (registry.bossEnemies.entities.size() != 0)
	{
		Entity boss = registry.bossEnemies.entities.front();
		Motion &boss_motion = registry.motions.get(boss);

		// check if boss is dying
		if (registry.deathTimers.has(boss))
		{
			// stop moving, die in place
			boss_motion.velocity = {0.f, 0.f};
		}
		else if (condition_playerDetected(elapsed_s, boss, player))
		{
			// only update boss when player is detected
			updateBoss(elapsed_s, boss, player, defense_mode);
		}

		boss_position = boss_motion.position;
		boss_exists = true;
	}

	//////////////////// BOID /////////////////////
	
	// only update boids every 10 frames
	if (frame_count % 10 != 0)
	{
		return;
	}
	if (registry.boidEnemies.entities.size() == 0)
		return;

	uint defense_boid_num = 0;
	int total_boids = registry.boidEnemies.entities.size();
	if (boss_exists)
	{
		if (defense_mode)
		{
			defense_boid_num = total_boids / 2; // half swarm boss
		}
		else
		{
			defense_boid_num = total_boids / 4; // quarter swarm boss
		}
	}

	for (Entity boid : registry.boidEnemies.entities)
	{
		Motion &boid_motion = registry.motions.get(boid);
		if (distance(player_position, boid_motion.position) > PLAYER_RADIUS)
		{
			boid_motion.velocity = {0.f, 0.f};
			continue;
		}
		
		vec2 swarm_target = player_position;
		if (defense_boid_num > 0)
		{
			swarm_target = boss_position;
			defense_boid_num--;
		}
		boidUpdate(elapsed_s, boid, player, swarm_target); // swarming only when player is detected
	}
	frame_count = 0;
}