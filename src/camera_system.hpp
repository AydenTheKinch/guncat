#pragma once

#include "common.hpp"
#include "tiny_ecs.hpp"
#include "components.hpp"
#include "tiny_ecs_registry.hpp"
#include "render_system.hpp"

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
