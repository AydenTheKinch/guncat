#pragma once
#include "common.hpp"
#include <vector>
#include <unordered_map>
#include "../ext/stb_image/stb_image.h"
#include "weapons/bullet_component.hpp"

#include "ai/ai_system_types.hpp"

// button struct
struct Button
{
	bool hovered = false; 
	bool selected = false; 
};

// Animation Type
enum ANIMATION_TYPE
{
	IDLE,
	WALK,
	JUMP,
	ATTACK,
	DEATH,
	HEALTH_ICON,
	SPIN,
	EXPLODE
};

// Animation Struct
struct Animation
{
	int type = IDLE;
	int frame_current = 0;
	float frame_counter = 100.0f;
};

// skin for cat
enum class Skin
{
	DEFAULT,
	CAT_SKIN_XMAS,
	CAT_SKIN_SLIME,
	CAT_SKIN_SCH,
	CAT_SKIN_RAINBOW
};

// Player component
struct Player
{
	bool right_wall_jump = false;
	bool left_wall_jump = false;
	bool is_on_ground = false;
	bool reflect_active = false;
	bool is_dead = false;
};

// anything that is deadly to the player on collision
// All enemy types: bullets, flyer, charger, etc.
struct Deadly
{
	int damage = 1;
};

struct Enemy
{
	ENEMY_TYPE enemy_type = ENEMY_TYPE::FLYER;
	float turn_timer_s = 0;
	float shoot_timer_s = 0;
	bool track_player = false; // track player even if behind enemy after first seen

	// not used by boss
	Entity health_bar_inner;
	Entity health_bar_outer;
	float collision_circle_radius = 0.f; // not used by boss
	vec2 collision_circle_offset = { 0.f , 0.f };
};

struct FlyerEnemy
{
};

struct BOIDEnemy
{
};

struct ChargerEnemy
{
};

struct BossEnemy
{
	vec2 spawn_origin = { 0.f , 0.f };
	float jump_timer_s = 0.f;
	float boid_spawn_timer_s = 0.f;

	// radius, x-offset, y-offset
	vec3 collision_circle_offset_jump = { 0.f, 0.f , 0.f };
	std::vector<vec3> collision_circle_offset_idle;
};

// shot by enemy
struct EnemyBullet
{
	bool reflected = false;
};

struct EnemyHealthBar
{
};

// anything that counts as a wall
struct Obstacle
{

};

// anything that counts as a ceiling
struct Ceiling
{

};


// anything the player can eat
struct Eatable
{

};

enum class COLLECTABLE_TYPE
{
	LORE1,
	LORE2,
	LORE3,
	GRENADE_LAUNCHER,
};


// anything the player can pick up
struct Collectable
{
	COLLECTABLE_TYPE type;
};

struct Character
{
	unsigned int TextureID; // ID handle of the glyph texture
	glm::ivec2 Size; // Size of glyph
	glm::ivec2 Bearing; // Offset from baseline to left/top of glyph
	unsigned int Advance; // Offset to advance to next glyph
	char character;
};

struct Text
{
	std::string info;
	vec3 color;
};


// the camera position
struct Camera
{
	vec2 position = {0, 0};
	float zoom = 0.85;
};

// TODO: Do we need the values saved in this component?
struct Crosshair
{
	float angle = 0; // in rad, relative to x-axis
	vec2 direction = { 0, 0 }; // unit vector from player entity to crosshair
	vec2 position = { 0, 0 }; // mouse position
};
enum WEAPON_TYPE
{
	RIFLE,
	GRENADE_LAUNCHER,
	NO_WEAPON
};
struct Weapon
{
	float damage = 0;
	float rate_of_fire = 0;
	float recoil = 0;
	int magazine_capactity = 0;
	int round_count = 0;
	float reload_time_ms = 0;
	float reload_timer = 0;
	bool reload_active = false;
	vec2 offsets = {-10.0f, 25.0f};
	WEAPON_TYPE weapon_type;
	Entity bullet_reload_entity;
};

// All data relevant to the shape and motion of entities
struct Motion {
	vec2 position = { 0, 0 };
	float angle = 0;
	vec2 velocity = { 0, 0 };
	vec2 scale = { 10, 10 };
	float angular_velocity = 0;
};



// Stucture to store collision information
struct Collision
{
	// Note, the first object is stored in the ECS container.entities
	Entity other; // the second object involved in the collision
	float left_most_collision = std::numeric_limits<float>::max();
	float right_most_collision = -std::numeric_limits<float>::max();
	float upper_most_collision = std::numeric_limits<float>::max();
	float bottom_most_collision = -std::numeric_limits<float>::max();
	Collision(Entity& other) { this->other = other; };
};

struct Gravity
{
	float gravity = 500.0f;
	float terminal_velocity = 500.0f;
};

struct Friction
{
	float ground_friction = 3.f;
	float air_friction = 1.f;
};

// player detection box
struct PatrolBox
{
	vec2 top_left_point = { 0, 0 };
	vec2 bottom_right_point = { 0, 0 };
};

struct Bounce
{
	float damping_factor = 0.8;
};

struct Timer
{
	float time_left_ms = 2000.0;
	float counter_ms = 1000;
};

struct Explosive
{

};

struct Grenade
{
	bool exploded = false;
};

struct Health
{
	int health = 3;
};

// Background Check
struct Background
{
};

// Data structure for toggling debug mode
struct Debug {
	bool in_debug_mode = 0;
	bool in_freeze_mode = 0;
	bool in_invincibility_mode = 0;
};
extern Debug debugging;

// Sets the brightness of the screen
struct ScreenState
{
	float darken_screen_factor = -1;
};

// A struct to refer to debugging graphics in the ECS
struct DebugComponent
{
	// Note, an empty struct has size 1
};


// A timer that will be associated to dying enemies
struct DeathTimer
{
	float time_remaining;
};

// Particles have a time to live before dissapearing.
struct Particle
{
	float counter_ttl;
};

// A timer that will be associated to dying salmon
struct InvincibilityTimer
{
	float counter_ms;
	float original_time;

	InvincibilityTimer(float time = 500) : counter_ms(time), original_time(time) {};
};

struct TriggerBox
{
	vec2 top_left_point = {0, 0};
	vec2 bottom_right_point = {0, 0};
};

struct AlphaBox
{
	float opacity;
};

struct LevelOut
{
	int level_index;
};

// Single Vertex Buffer element for non-textured meshes (coloured.vs.glsl & salmon.vs.glsl)
struct ColoredVertex
{
	vec3 position;
	vec3 color;
};

// Single Vertex Buffer element for textured sprites (textured.vs.glsl)
struct TexturedVertex
{
	vec3 position;
	vec2 texcoord;
};

// Mesh datastructure for storing vertex and index buffers
struct Mesh
{
	static bool loadFromOBJFile(std::string obj_path, std::vector<ColoredVertex>& out_vertices, std::vector<uint16_t>& out_vertex_indices, vec2& out_size);
	vec2 original_size = {1,1};
	std::vector<ColoredVertex> vertices;
	std::vector<uint16_t> vertex_indices;
};

// UI for ortho rendering
struct HUD
{
};

struct SpinCoolDown
{
	float cooldown_timer = 0.f;
	float cooldown_duration = 500.0f;
};

// for end credit scene
struct EndGameTrigger
{
};

/**
 * The following enumerators represent global identifiers refering to graphic
 * assets. For example TEXTURE_ASSET_ID are the identifiers of each texture
 * currently supported by the system.
 *
 * So, instead of referring to a game asset directly, the game logic just
 * uses these enumerators and the RenderRequest struct to inform the renderer
 * how to structure the next draw command.
 *
 * There are 2 reasons for this:
 *
 * First, game assets such as textures and meshes are large and should not be
 * copied around as this wastes memory and runtime. Thus separating the data
 * from its representation makes the system faster.
 *
 * Second, it is good practice to decouple the game logic from the render logic.
 * Imagine, for example, changing from OpenGL to Vulkan, if the game logic
 * depends on OpenGL semantics it will be much harder to do the switch than if
 * the renderer encapsulates all asset data and the game logic is agnostic to it.
 *
 * The final value in each enumeration is both a way to keep track of how many
 * enums there are, and as a default value to represent uninitialized fields.
 */

enum class TEXTURE_ASSET_ID {
	LEVEL0,
	LEVEL1,
	LEVEL2,
	LEVEL3,

	CAT_IDLE,
	CAT_WALK,
	CAT_JUMP,
	CAT_SPIN,
	CAT_DEATH,
	FLOOR,
	WALL,
	ENEMY_BOSS_IDLE,
	ENEMY_BOSS_JUMP,
	ENEMY_BOSS_DEATH,
	ENEMY_FLYER,
	ENEMY_FLYER_DEATH,
	ENEMY_CHARGER,
	ENEMY_CHARGER_ATTACK,
	ENEMY_CHARGER_DEATH,
	ENEMY_BULLET,
	RIFLE_IDLE,
	RIFLE_ATTACK,
	BULLET_LONG,
	BULLET_SHORT,
	BULLET_ROUND,
	LAB_TILESET,
	PLAYER_HEALTH,
	HUD_CONTAINER,
	RELOADED_TEXT,
	GRENADE_LAUNCHER_IDLE,
	GRENADE_LAUNCHER_ATTACK,
	GRENADE,
	GRENADE_EXPLODE,
	DEAD,

	MAIN_MENU,
	BOX_MENU,
	PAUSE_MENU,
	LEVEL_MENU,
	SUMMARY_MENU,
	START_BUTTON,
	MENU_BUTTON,
	OPTIONS_BUTTON,
	RESUME_BUTTON,
	BACK_BUTTON,
	QUIT_BUTTON,
	START_BUTTON_CLICKED,
	MENU_BUTTON_CLICKED,
	OPTIONS_BUTTON_CLICKED,
	RESUME_BUTTON_CLICKED,
	BACK_BUTTON_CLICKED,
	QUIT_BUTTON_CLICKED,
	OUTFIT_BUTTON,
	OUTFIT_BUTTON_CLICKED,
	LORE_BUTTON,
	LORE_BUTTON_CLICKED,
	RESTART_BUTTON,
	RESTART_BUTTON_CLICKED,
	LVL_1_BUTTON,
	LVL_2_BUTTON,
	LVL_3_BUTTON,
	LVL_1_BUTTON_CLICKED,
	LVL_2_BUTTON_CLICKED,
	LVL_3_BUTTON_CLICKED,
	LVL_2_BUTTON_CLICKED_LOCKED,
	LVL_3_BUTTON_CLICKED_LOCKED,
	CAT_SKIN,
	CAT_SKIN_SELECTED,
	CAT_SKIN_XMAS,
	CAT_SKIN_XMAS_LOCKED,
	CAT_SKIN_XMAS_SELECTED,
	CAT_SKIN_SLIME,
	CAT_SKIN_SLIME_LOCKED,
	CAT_SKIN_SLIME_SELECTED,
	CAT_SKIN_SCH,
	CAT_SKIN_SCH_LOCKED,
	CAT_SKIN_SCH_SELECTED,
	CAT_SKIN_RAINBOW,
	CAT_SKIN_RAINBOW_LOCKED,
	CAT_SKIN_RAINBOW_SELECTED,

	CAT_DEFAULT_TEXT,
	CAT_XMAS_TEXT,
	CAT_SLIME_TEXT,
	CAT_SCH_TEXT,
	CAT_RAINBOW_TEXT,

	CAT_IDLE_XMAS,
	CAT_WALK_XMAS,
	CAT_JUMP_XMAS,
	CAT_SPIN_XMAS,
	CAT_DEATH_XMAS,

	CAT_IDLE_SLIME,
	CAT_WALK_SLIME,
	CAT_JUMP_SLIME,
	CAT_SPIN_SLIME,
	CAT_DEATH_SLIME,

	CAT_IDLE_SCH_ALIVE,
	CAT_WALK_SCH_ALIVE,
	CAT_JUMP_SCH_ALIVE,
	CAT_SPIN_SCH_ALIVE,
	CAT_IDLE_SCH_DEAD,
	CAT_WALK_SCH_DEAD,
	CAT_JUMP_SCH_DEAD,
	CAT_SPIN_SCH_DEAD,
	CAT_DEATH_SCH,

	CAT_IDLE_RAINBOW,
	CAT_WALK_RAINBOW,
	CAT_JUMP_RAINBOW,
	CAT_SPIN_RAINBOW,
	CAT_DEATH_RAINBOW,

	NOTE_1,
	NOTE_2,
	NOTE_3,
	NOTE_1_ICON,
	NOTE_2_ICON,
	NOTE_3_ICON,
	NOTE_1_ICON_SELECTED,
	NOTE_2_ICON_SELECTED,
	NOTE_3_ICON_SELECTED,
	NOTE_PICKUP,
	CLOSE,
	CLOSE_SELECTED,

	BOSS_HEALTH_BAR,
	BOSS_HEALTH_BACKGROUND,
	ENEMY_HEALTH_BAR_OUTER,
	ENEMY_HEALTH_BAR_INNER,

	END_GAME_TRIGGER,
	CREDIT_LIST,
  
	TEXTURE_COUNT
};
const int texture_count = (int)TEXTURE_ASSET_ID::TEXTURE_COUNT;

enum class EFFECT_ASSET_ID {
	COLOURED,
	SALMON,
	TEXTURED,
	WATER,
	EGG,
	EFFECT_COUNT
};
const int effect_count = (int)EFFECT_ASSET_ID::EFFECT_COUNT;

enum class GEOMETRY_BUFFER_ID {
	SALMON,
	SPRITE,
	DEBUG_LINE,
	PARTICLE,
	SCREEN_TRIANGLE,
	
	CAT_IDLE,
	CAT_WALK,
	CAT_JUMP,
	CAT_SPIN,
	CAT_DEATH,	
	ENEMY_BOSS_IDLE,
	ENEMY_BOSS_JUMP,
	ENEMY_BOSS_DEATH,
	ENEMY_FLYER,
	ENEMY_FLYER_DEATH,
	ENEMY_CHARGER,
	ENEMY_CHARGER_ATTACK,
	ENEMY_CHARGER_DEATH,
	WEAPON_IDLE,
	WEAPON_ATTACK,
	PLAYER_HEALTH,
	RIFLE_IDLE,
	RIFLE_ATTACK,
	LAB_TILESET,
	GRENADE_LAUNCHER_IDLE,
	GRENADE_LAUNCHER_ATTACK,
	GRENADE_EXPLODE,
	GEOMETRY_COUNT
};
const int geometry_count = (int)GEOMETRY_BUFFER_ID::GEOMETRY_COUNT;

struct RenderRequest
{
	TEXTURE_ASSET_ID used_texture = TEXTURE_ASSET_ID::TEXTURE_COUNT;
	EFFECT_ASSET_ID used_effect = EFFECT_ASSET_ID::EFFECT_COUNT;
	GEOMETRY_BUFFER_ID used_geometry = GEOMETRY_BUFFER_ID::GEOMETRY_COUNT;
};

struct MenuElementAttributes
{
	TEXTURE_ASSET_ID texture_id;
	vec2 position;
	vec2 scale;
};

const std::vector<MenuElementAttributes> lore_note_array{
	{TEXTURE_ASSET_ID::NOTE_1_ICON, {-350, 0}, {120, 120}},
	{TEXTURE_ASSET_ID::NOTE_2_ICON, {0, 0}, {120, 120}},
	{TEXTURE_ASSET_ID::NOTE_3_ICON, {350, 0}, {120, 120}}
};

const std::vector<MenuElementAttributes> unlocked_outfits{
	{TEXTURE_ASSET_ID::CAT_SKIN_XMAS, {0, -150}, {130, 120}},
	{TEXTURE_ASSET_ID::CAT_SKIN_SLIME, {350, -150}, {130, 120}},
	{TEXTURE_ASSET_ID::CAT_SKIN_SCH, {-175, 50}, {130, 120}},
	{TEXTURE_ASSET_ID::CAT_SKIN_RAINBOW, {175, 50}, {130, 120}}
};

const std::vector<MenuElementAttributes> outfit_texts{
	{TEXTURE_ASSET_ID::CAT_XMAS_TEXT, {0, -60}, {130, 60}},
	{TEXTURE_ASSET_ID::CAT_SLIME_TEXT, {350, -60}, {130, 60}},
	{TEXTURE_ASSET_ID::CAT_SCH_TEXT, {-175, 130}, {160, 60}},
	{TEXTURE_ASSET_ID::CAT_RAINBOW_TEXT, {175, 130}, {130, 60}}
};

const std::vector<MenuElementAttributes> locked_outfits{
	{TEXTURE_ASSET_ID::CAT_SKIN_XMAS_LOCKED, {0, -150}, {130, 120}},
	{TEXTURE_ASSET_ID::CAT_SKIN_SLIME_LOCKED, {350, -150}, {130, 120}},
	{TEXTURE_ASSET_ID::CAT_SKIN_SCH_LOCKED, {-175, 50}, {130, 120}},
	{TEXTURE_ASSET_ID::CAT_SKIN_RAINBOW_LOCKED, {175, 50}, {130, 120}}
};
