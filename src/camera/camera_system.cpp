#include <camera/camera_system.hpp>
#include <algorithm>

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
	//// grabbing player position to use as inital position for now, can definitely change later
	//vec2 player_pos = registry.motions.get(registry.players.entities[0]).position;
	//auto camera = registry.cameras.entities[0];
	//vec2 &camera_pos = registry.cameras.get(camera).position;

	//camera_pos.x = player_pos.x;
	//camera_pos.y = player_pos.y;
    // Grabbing player and crosshair positions
    Motion& player_motions = registry.motions.get(registry.players.entities[0]);
    vec2 player_pos = player_motions.position;
    vec2 crosshair_pos = registry.crosshairs.get(registry.crosshairs.entities[0]).position;

    auto camera_entity = registry.cameras.entities[0];
    vec2& camera_pos = registry.cameras.get(camera_entity).position;

    // Set camera to follow the player
    camera_pos = player_pos;

    // Calculate the distance between the player and the crosshair
    float distance = length(crosshair_pos - player_pos);

    // Define zoom parameters
    float base_zoom = 0.8f;       // Default zoom (normal view)
    float max_zoom = 0.5f;        // Maximum zoom out (2x zoom distance)
    float zoom_distance = 900.0f; // Distance at which max zoom occurs
    float deadzone_radius = 400.0f; // Deadzone radius around the player

    // Calculate target zoom based on distance outside the deadzone
    float target_zoom = base_zoom;
    if (distance > deadzone_radius)
    {
        // Normalize the distance to start zooming after the deadzone
        float adjusted_distance = distance - deadzone_radius;
        target_zoom = mix(base_zoom, max_zoom, std::min(adjusted_distance / (zoom_distance - deadzone_radius), 1.0f));
    }

    // Smooth the zoom transition (lower smoothing_factor = slower zooming)
    float smoothing_factor = 0.02f; // Very slow zoom adjustment
    registry.cameras.get(camera_entity).zoom = 
        mix(registry.cameras.get(camera_entity).zoom, target_zoom, smoothing_factor);

    // Optionally, clamp the zoom to ensure it doesn't go beyond desired limits
    registry.cameras.get(camera_entity).zoom = clamp(
        registry.cameras.get(camera_entity).zoom, max_zoom, base_zoom);
}



