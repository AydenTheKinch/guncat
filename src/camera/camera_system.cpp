#include <camera/camera_system.hpp>

Entity CameraSystem::createCamera()
{
	auto entity = Entity();

	// Setting initial motion values
	Camera &currentCamera = registry.cameras.emplace(entity);

	return entity;
}

mat3 CameraSystem::createViewMatrix(Entity currentCamera)
{
	// Get the player's position
	Camera camera = registry.cameras.get(currentCamera);

	// The view matrix translates the world in the opposite direction of the player’s position
	// Negative because we want to move the world relative to the player
	// multiplying this by a scalar parralaxed the player model
	float tx = (-camera.position.x + window_width_px / 2.0f); 
	float ty = (-camera.position.y + window_height_px / 2.0f);

	mat3 viewMatrix = {{1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {tx, ty, 1.f}};

	return viewMatrix * camera.zoom;
}

void CameraSystem::step(float elapsed_ms)
{
	// grabbing player position to use as inital position for now, can definitely change later
	vec2 player_pos = registry.motions.get(registry.players.entities[0]).position;
	auto camera = registry.cameras.entities[0];
	vec2 &camera_pos = registry.cameras.get(camera).position;

	camera_pos.x = player_pos.x;
	camera_pos.y = player_pos.y;
}



