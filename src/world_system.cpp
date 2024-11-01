// Header
#include "world_system.hpp"
#include "world_init.hpp"

// stlib
#include <cassert>
#include <sstream>

#include "bullet_system.hpp"
#include "physics_system.hpp"
#include "weapon_system.hpp"

// create the underwater world
WorldSystem::WorldSystem()
	: points(0) {
	// Seeding rng with random device
	rng = std::default_random_engine(std::random_device()());
}

WorldSystem::~WorldSystem() {
	
	// destroy music components
	if (background_music != nullptr)
		Mix_FreeMusic(background_music);
	if (salmon_dead_sound != nullptr)
		Mix_FreeChunk(salmon_dead_sound);
	if (salmon_eat_sound != nullptr)
		Mix_FreeChunk(salmon_eat_sound);

	Mix_CloseAudio();

	// Destroy all created components
	registry.clear_all_components();

	// Close the window
	glfwDestroyWindow(window);
}

// Debugging
namespace {
	void glfw_err_cb(int error, const char *desc) {
		fprintf(stderr, "%d: %s", error, desc);
	}
}

// World initialization
// Note, this has a lot of OpenGL specific things, could be moved to the renderer
GLFWwindow* WorldSystem::create_window() {
	///////////////////////////////////////
	// Initialize GLFW
	glfwSetErrorCallback(glfw_err_cb);
	if (!glfwInit()) {
		fprintf(stderr, "Failed to initialize GLFW");
		return nullptr;
	}

	//-------------------------------------------------------------------------
	// If you are on Linux or Windows, you can change these 2 numbers to 4 and 3 and
	// enable the glDebugMessageCallback to have OpenGL catch your mistakes for you.
	// GLFW / OGL Initialization
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);
#if __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
	glfwWindowHint(GLFW_RESIZABLE, 0);

	// Create the main window (for rendering, keyboard, and mouse input)
	window = glfwCreateWindow(window_width_px, window_height_px, "Salmon Game Assignment", nullptr, nullptr);
	if (window == nullptr) {
		fprintf(stderr, "Failed to glfwCreateWindow");
		return nullptr;
	}

	// Setting callbacks to member functions (that's why the redirect is needed)
	// Input is handled using GLFW, for more info see
	// http://www.glfw.org/docs/latest/input_guide.html
	glfwSetWindowUserPointer(window, this);
	auto key_redirect = [](GLFWwindow* wnd, int _0, int _1, int _2, int _3) { ((WorldSystem*)glfwGetWindowUserPointer(wnd))->on_key(_0, _1, _2, _3); };
	auto cursor_pos_redirect = [](GLFWwindow* wnd, double _0, double _1) { ((WorldSystem*)glfwGetWindowUserPointer(wnd))->on_mouse_move({ _0, _1 }); };
	auto mouse_button_redirect = [](GLFWwindow *wnd, int _0, int _1, int _2)
	{ ((WorldSystem *)glfwGetWindowUserPointer(wnd))->on_mouse_input(_0, _1, _2); };

	// TODO: Set up the MouseButton callback to detect left and right clicks!
	//auto mouse_cursor_redirect = [](GLFWwindow *wnd, int _0, int _1) {((WorldSystem *)glfwGetWindowUserPointer(wnd))->on_mouse_click({_0, _1}); };
	//glfwSetMouseButtonCallback(window, mouse_cursor_redirect);
	glfwSetKeyCallback(window, key_redirect);
	glfwSetCursorPosCallback(window, cursor_pos_redirect);
	glfwSetMouseButtonCallback(window, mouse_button_redirect);

	//////////////////////////////////////
	// Loading music and sounds with SDL
	if (SDL_Init(SDL_INIT_AUDIO) < 0) {
		fprintf(stderr, "Failed to initialize SDL Audio");
		return nullptr;
	}
	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) == -1) {
		fprintf(stderr, "Failed to open audio device");
		return nullptr;
	}

	background_music = Mix_LoadMUS(audio_path("music.wav").c_str());
	salmon_dead_sound = Mix_LoadWAV(audio_path("death_sound.wav").c_str());
	salmon_eat_sound = Mix_LoadWAV(audio_path("eat_sound.wav").c_str());


	if (background_music == nullptr || salmon_dead_sound == nullptr || salmon_eat_sound == nullptr) {
		fprintf(stderr, "Failed to load sounds\n %s\n %s\n %s\n %s \n make sure the data directory is present",
		audio_path("music.wav").c_str(),
		audio_path("death_sound.wav").c_str(),
		audio_path("eat_sound.wav").c_str(),
		audio_path("gunshot_sound.wav").c_str(),
		audio_path("mag_empty_sound.wav").c_str());
		return nullptr;
	}

	return window;
}

void WorldSystem::init(RenderSystem* renderer_arg) {
	this->renderer = renderer_arg;
	// Playing background music indefinitely
	Mix_PlayMusic(background_music, -1);
	fprintf(stderr, "Loaded music\n");

	// Set all states to default
    restart_game();

}

//TODO: might want to move this to a dedicated level_system file
void WorldSystem::create_world() {
	// floor
	createObstacle(renderer, {window_width_px / 2, window_height_px + 50}, ObstacleType::PLATFORM );
	// ceiling
	createObstacle(renderer, {window_width_px / 2, -125}, ObstacleType::PLATFORM);
	// right wall
	createObstacle(renderer, {window_width_px + 120, window_height_px - 150}, ObstacleType::WALL);
	// left wall
	createObstacle(renderer, {-130, window_height_px - 150}, ObstacleType::WALL);
}

// Update our game world
bool WorldSystem::step(float elapsed_ms_since_last_update) {
	// Updating window title with points
	std::stringstream title_ss;
	title_ss << "Points: " << points;
	glfwSetWindowTitle(window, title_ss.str().c_str());

	// Remove debug info from the last step
	while (registry.debugComponents.entities.size() > 0)
	    registry.remove_all_components_of(registry.debugComponents.entities.back());

	return true;
}

// Reset the world state to its initial state, useful for debugging
void WorldSystem::restart_game() {
	// Debugging for memory/component leaks
	registry.list_all_components();
	printf("Restarting\n");

	// Remove all entities that we created
	// All that have a motion, we could also iterate over all fish, eels, ... but that would be more cumbersome
	while (registry.motions.entities.size() > 0)
	    registry.remove_all_components_of(registry.motions.entities.back());

	// Debugging for memory/component leaks
	registry.list_all_components();

	// create a new Player
	player = createPlayer(renderer, { 100, window_height_px - 400 });
	//registry.colors.insert(player, {1, 0.8f, 0.8f});

	// crate a new Crosshair
	if(registry.crosshairs.size() == 0) crosshair = createCrosshair();

	create_world();

	//create weapon
	weapon_system.set_equipped_weapon(createWeapon(renderer, {100, 100}, 200.0, 250.0, 250.0, 5, 2500.0));
	equipped_weapon = weapon_system.get_equipped_weapon();

	// create enemies - location hardcoded for now
	createEnemyFlyer(renderer, {window_width_px - 500, window_height_px - 500}, {window_width_px - 700, 100},
					 {window_width_px - 100, window_height_px - 200});
	createEnemyFlyer(renderer, {window_width_px - 100, window_height_px - 200}, {200, window_height_px - 200},
					   {window_width_px - 100, window_height_px - 200});
}


bool leftCollide(Motion& motion, Motion& other_motion){
	return (motion.velocity.x < 0 &&
			abs(motion.position.x - (other_motion.position.x + other_motion.scale.x / 2)) <= abs(motion.scale.x / 2) &&
			!(other_motion.position.y - other_motion.scale.y / 2 - motion.position.y >= motion.scale.y / 2 - 1 &&
			  !(motion.position.x - (other_motion.position.y + other_motion.scale.y / 2) >= motion.scale.y / 2 - 1)));
}

bool rightCollide(Motion &motion, Motion &other_motion)
{
	return (motion.velocity.x > 0 &&
			abs((other_motion.position.x - other_motion.scale.x / 2) - motion.position.x) <= abs(motion.scale.x / 2) &&
			!(other_motion.position.y - other_motion.scale.y / 2 - motion.position.y >= motion.scale.y / 2 - 1 &&
			  !(motion.position.x - (other_motion.position.y + other_motion.scale.y / 2) >= motion.scale.y / 2 - 1)));
}

bool topCollide(Motion &motion, Motion &other_motion) {
	return (motion.velocity.y > 0 &&
			other_motion.position.y - other_motion.scale.y / 2 - motion.position.y >= motion.scale.y / 2 - 20 &&
			other_motion.position.x - other_motion.scale.x / 2 < motion.position.x + abs(motion.scale.x / 2) &&
			motion.position.x - abs(motion.scale.x / 2) < other_motion.position.x + other_motion.scale.x / 2);
}


bool bottomCollide(Motion &motion, Motion &other_motion){
	return (motion.velocity.y < 0 &&
			motion.position.y - (other_motion.position.y + other_motion.scale.y / 2) >= motion.scale.y / 2 - 20 &&
			other_motion.position.x - other_motion.scale.x / 2 < motion.position.x + abs(motion.scale.x / 2) &&
			motion.position.x - abs(motion.scale.x / 2) < other_motion.position.x + other_motion.scale.x / 2);
}


// Compute collisions between entities
void WorldSystem::handle_collisions() {
	// Loop over all collisions detected by the physics system
	auto& collisionsRegistry = registry.collisions;
	for (uint i = 0; i < collisionsRegistry.components.size(); i++) {
		// The entity and its collider
		Entity entity = collisionsRegistry.entities[i];
		Entity entity_other = collisionsRegistry.components[i].other;

		// for now, we are only interested in collisions that involve the salmon
		if (registry.players.has(entity)) {

			// TODO: should move bounce behavior out of world_system.cpp
			Motion &motion = registry.motions.get(entity);


			if (registry.obstacles.has(entity_other))
			{
				// TODO: should move bounce behavior out of world_system.cppd
				Motion &motion = registry.motions.get(entity);
				Motion other_motion = registry.motions.get(entity_other);

				if(leftCollide(motion, other_motion)){
					motion.position.x = other_motion.position.x + other_motion.scale.x/2 + abs(motion.scale.x/2);
				} 
				else if(rightCollide(motion, other_motion)){
					motion.position.x = other_motion.position.x - other_motion.scale.x/2 - abs(motion.scale.x/2);
				}

				// falling
				if (topCollide(motion, other_motion))
				{
					motion.position.y = other_motion.position.y - other_motion.scale.y/2 - motion.scale.y/2;
					motion.velocity.y = 0;
					playerInputSystem.isOnGround = true;
				}
				else if(bottomCollide(motion, other_motion)){
					motion.position.y = other_motion.position.y + other_motion.scale.y/2 + motion.scale.y/2;
					motion.velocity.y = 0;
				}

			}

			if (registry.deadlys.has(entity_other))
			{
				// just restart game on enemy collision for now
				restart_game();
			}
		}
		else if(registry.bullets.has(entity))
		{
			if(registry.players.has(entity_other) || registry.weapons.has(entity_other)) continue;

			registry.remove_all_components_of(entity);

			if(registry.deadlys.has(entity_other)) registry.remove_all_components_of(entity_other);
		}
	}

	// Remove all collisions from this simulation step
	registry.collisions.clear();
}

// Should the game be over ?
bool WorldSystem::is_over() const {
	return bool(glfwWindowShouldClose(window));
}

// On key callback
void WorldSystem::on_key(int key, int, int action, int mod) {

	Motion &motion = registry.motions.get(player);
	playerInputSystem.processKeyInput(player, motion, key, action, window);
  
	// Resetting game
	if (action == GLFW_RELEASE && key == GLFW_KEY_R) {
		int w, h;
		glfwGetWindowSize(window, &w, &h);

        restart_game();
	}

	// Debugging
	if (key == GLFW_KEY_D) {
		if (action == GLFW_RELEASE)
			debugging.in_debug_mode = false;
		else
			debugging.in_debug_mode = true;
	}
}


void WorldSystem::on_mouse_input(int button, int action, int mod) {
	Weapon &weapon = registry.weapons.get(equipped_weapon);
	Motion &motion = registry.motions.get(player);
	Crosshair &ch = registry.crosshairs.get(crosshair);
	playerInputSystem.processMouseInput(equipped_weapon, motion, weapon, ch, button, action, window);

}

void WorldSystem::on_mouse_move(vec2 mouse_position)
{
	Entity camera_entity = registry.cameras.entities[0];
	vec2 camera_pos = registry.cameras.get(camera_entity).position;

	// adjust calculations by camera position
	float tx = -camera_pos.x + window_width_px / 2.0f; 
	float ty = -camera_pos.y + window_height_px / 2.0f;

	// Convert the mouse position from screen space to world space
	mat3 view = {{1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {tx, ty, 1.f}};

	mat3 inverse_view = inverse(view); // Get the inverse of the view matrix, not 100% sure why but it works

	// Convert mouse position from screen space to world coordinates
	vec3 mouse_world = inverse_view * vec3(mouse_position, 1.0f);

	Motion &motion = registry.motions.get(player);

	vec2 player_position = motion.position;

	vec2 difference = vec2(mouse_world.x, mouse_world.y) - player_position;

	Motion &gun_motion = registry.motions.get(equipped_weapon);


	Crosshair &ch = registry.crosshairs.get(crosshair);
	ch.direction = normalize(difference);

	ch.angle = atan2(difference.y, difference.x);

	ch.position = vec2(mouse_world.x, mouse_world.y);

	if (abs(ch.angle) > 1.5)
	{
		motion.scale = vec2{-PLAYER_BB_WIDTH, PLAYER_BB_HEIGHT};
		gun_motion.scale = vec2{WEAPON_BB_WIDTH, -WEAPON_BB_HEIGHT};
	}
	else
	{
		motion.scale = vec2{PLAYER_BB_WIDTH, PLAYER_BB_HEIGHT};
		gun_motion.scale = vec2{WEAPON_BB_WIDTH, WEAPON_BB_HEIGHT};
	}
	
	// update weapon angle
	weapon_system.updateWeaponAngle(equipped_weapon, ch.angle);

}

