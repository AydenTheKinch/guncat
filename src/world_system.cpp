// Header
#include "world_system.hpp"
#include "world_init.hpp"

// stlib
#include <cassert>
#include <sstream>

#include "bullet_system.hpp"
#include "physics_system.hpp"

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
	gunshot_sound = Mix_LoadWAV(audio_path("gunshot_sound.wav").c_str());

	if (background_music == nullptr || salmon_dead_sound == nullptr || salmon_eat_sound == nullptr || gunshot_sound == nullptr) {
		fprintf(stderr, "Failed to load sounds\n %s\n %s\n %s\n %s \n make sure the data directory is present",
			audio_path("music.wav").c_str(),
			audio_path("death_sound.wav").c_str(),
			audio_path("eat_sound.wav").c_str(),
			audio_path("gunshot_sound.wav").c_str());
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
	createFloor(renderer, { window_width_px/2 , window_height_px + 50});
	//createFloor(renderer, {200, 200});
}

// Update our game world
bool WorldSystem::step(float elapsed_ms_since_last_update) {
	// Updating window title with points
	std::stringstream title_ss;
	title_ss << "Points: " << points;
	glfwSetWindowTitle(window, title_ss.str().c_str());

	// update the player's position
	Motion &player_motion = registry.motions.get(player);
	vec2 player_position = player_motion.position;

	// make the weapon follow the player
	if (registry.motions.has(equipped_weapon))
	{
		Motion &weapon_motion = registry.motions.get(equipped_weapon);
		// set the weapon's position to be player's loc + offset
		weapon_motion.position = player_position + vec2(0, 15.0f);
	}

	// // update recoil timer
	//if (recoil_timer > 0.0f)
	//{
	//	recoil_timer -= elapsed_ms_since_last_update;
	//	if (recoil_timer <= 0.0f)
	//	{
	//		// recoil timer finished, reset weapon position
	//		if (registry.motions.has(equipped_weapon))
	//		{
	//			Motion &weapon_motion = registry.motions.get(equipped_weapon);
	//			weapon_motion.position.x += recoil_distance; // reset to original position
	//		}
	//	}
	//}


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

	//create gun
	equipped_weapon = createWeapon(renderer,{ 100, 100 }, 200.0, 250.0, 250.0);

	// create flyer enemy - location hardcoded for now
	createEnemyFlyer(renderer, {window_width_px - 400, window_height_px - 300}, {100, window_height_px - 300},
					 {window_width_px - 100, window_height_px - 300});

	create_world();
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
			//Player& player = registry.players.get(entity);

			// Checking Player - Floor collisions
			//if (registry.floors.has(entity_other)) {
			//	//TODO: should move bounce behavior out of world_system.cpp
			//	std::cout << "bounced!" << std::endl;
			//	Motion& motions = registry.motions.get(entity);
			//	motions.velocity.y *= -0.5;
	
			//}

			if (registry.floors.has(entity_other))
			{
				// TODO: should move bounce behavior out of world_system.cpp
				Motion &motion = registry.motions.get(entity);
				//

				if (motion.velocity.y > 0)
				{
					motion.velocity.y = 0.0;
					playerInputSystem.isOnGround = true;
				};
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
	playerInputSystem.processInput(motion, key, action, window);
  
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
	if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
	{
		Motion &motion = registry.motions.get(player);
		Crosshair &ch = registry.crosshairs.get(crosshair);
		Weapon &weapon = registry.weapons.get(equipped_weapon);
		motion.velocity = ch.direction * -1.0f * weapon.recoil;
		bullet_system.spawn_bullet(BulletType::ROUND_BULLET);
		Mix_PlayChannel(-1, gunshot_sound, 0);
	}
}

void WorldSystem::on_mouse_move(vec2 mouse_position) {
	// TODO: Insert cursor tracking functionality. Very similair implementation of angles as A1.
	
	// TODO: check player is still alive
	Crosshair& ch = registry.crosshairs.get(crosshair);
	Motion &motion = registry.motions.get(player);

	vec2 difference = mouse_position - motion.position;
	ch.direction = normalize(difference);
	ch.angle = atan2(difference.y, difference.x);
	ch.position = mouse_position;
	// std::cout << "angle: " << ch.angle << std::endl;

	if (registry.motions.has(equipped_weapon))
	{
		Motion &weapon_motion = registry.motions.get(equipped_weapon);
		weapon_motion.angle = ch.angle;
	}
}

