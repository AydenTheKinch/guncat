#pragma once

#include <vector>

#include "engine/tiny_ecs_registry.hpp"
#include "common.hpp"
#include "ai_behavior_tree.hpp"

class AISystem
{
public:
	AISystem() 
	{
		createFlyerBT();
		createChargerBT();
	}

	void step(float elapsed_ms);

private:
	void createFlyerBT();
	void createChargerBT();

	void traverseFlyerBT(float elapsed_s, Entity &enemy, Entity &player);	
	void traverseChargerBT(float elapsed_s, Entity &enemy, Entity &player);

	std::shared_ptr<BTNode> flyer_root_node;
	std::shared_ptr<BTNode> charger_root_node;
	uint frame_count = 0;
};
