#pragma once

#include <iostream>
#include "tiny_ecs_registry.hpp"

class CleanupSystem {
	float bullet_max_range_to_player = 3000.f;

	void cleanup_bullets();

public:
	void cleanup();
};



