enum class ENEMY_TYPE
{
	FLYER,
	CHARGER,
	BOSS,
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
