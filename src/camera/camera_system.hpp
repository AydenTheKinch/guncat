#pragma once

#include "common.hpp"
#include "engine/tiny_ecs.hpp"
#include "engine/components.hpp"
#include "engine/tiny_ecs_registry.hpp"
#include "renderer/render_system.hpp"

// Track and manipulate camera position in game state
class CameraSystem
{
static unsigned int currentCamera;
public:
	void step(float elapsed_ms);
	Entity createCamera();
	static mat3 createViewMatrix(Entity camera);

	CameraSystem() = default;
};
