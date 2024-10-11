#pragma once

#include <iostream>
#include "tiny_ecs_registry.hpp"

class CleanupSystem {
	void cleanup_bullets();

public:
	void cleanup();
};



