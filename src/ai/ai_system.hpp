#pragma once

#include <vector>

#include "engine/tiny_ecs_registry.hpp"
#include "common.hpp"
#include "ai_behavior_tree.hpp"

class AISystem
{
public:
	AISystem() { createBT();}

	void step(float elapsed_ms);

private:
	void createBT();
	void traverseBT(float elapsed_s, Entity &enemy, Entity &player);

	std::shared_ptr<BTNode> root_node;
	uint frame_count = 0;
};
