enum class ENEMY_TYPE
{
	FLYER,
	BOID,
	CHARGER,
	BOSS,
	BULLET,
	ENEMY_TYPE_COUNT
};

enum class BT_STATUS
{
	SUCCESS,
	FAILURE
};

// could move this to Enemy component to customize behavior more
const float PATROL_SPEED = 100.f;
const float PATROL_TURN_WAIT = 2.f; // chance to turn every 2s

const float ENEMY_MAX_SPEED = 1500.f;
const float ENEMY_ACCELERATION = 0.7f;

const vec2 ENEMY_COLLISION_RANGE = {500.f, 130.f};

// during approach behavior, pace back and forth, but keeping safety distance from player
const float ENEMY_SAFETY_DISTANCE = 50.f; // must be less than ENEMY_COLLISION_RANGE.x
const float ENEMY_PACE_DISTANCE = 200.f;

const int ATTACK_HEALTH_THRESHOLD = 2;

const float SLIME_BULLET_SPEED = 200.f;
const float SLIME_SHOOT_COOLDOWN = 2.f; // how many seconds until next shot


// BOID constants
// force is just normalized direction
// weight is the amount of velocity applied
constexpr float BOID_SLIME_SHOOT_COOLDOWN = 3.f; // seconds
constexpr uint MAX_BOID_COUNT = 10;

constexpr float SEPARATION_RADIUS = 100.0f;
constexpr float ALIGNMENT_RADIUS = 170.0f;
constexpr float COHESION_RADIUS = 170.0f;

constexpr float MIN_SWARM_DISTANCE = 150.0f;
constexpr float SWARM_RADIUS = 250.f;

constexpr float EDGE_BUFFER = 60.f;

constexpr float MAX_BOID_SPEED = 200.0f;

// weights
constexpr float SEPARATION_WEIGHT = 60.f;
constexpr float ALIGNMENT_WEIGHT = 20.0f;
constexpr float COHESION_WEIGHT = 30.0f;

constexpr float SWARM_FORCE_WEIGHT = 80.0f;

constexpr float EDGE_AVOIDANCE_WEIGHT = 200.0f;

constexpr float JITTER_WEIGHT = 30.f;

// notes:
// force is just normalized direction
// weight is the amount of velocity applied

// boss
constexpr int BOSS_HEALTH_THRESHOLD = 3; // when boss should start defending
constexpr float BOSS_JUMP_COOLDOWN = 3.f; // seconds
constexpr float BOSS_BOID_SPAWN_COOLDOWN = 2.f; // seconds

// distance for enemies to be inactive
constexpr float PLAYER_RADIUS = (window_height_px + window_width_px) / 2 + 500;
