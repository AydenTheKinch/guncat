#pragma once
#include <vector>

#include "tiny_ecs.hpp"
#include "components.hpp"

class ECSRegistry
{
	// Callbacks to remove a particular or all entities in the system
	std::vector<ContainerInterface*> registry_list;

public:
	// Manually created list of all components this game has
	ComponentContainer<EnemyHealthBar> enemyHealthBars;
	ComponentContainer<BossEnemy> bossEnemies;
	ComponentContainer<BOIDEnemy> boidEnemies;
	ComponentContainer<FlyerEnemy> flyerEnemies;
	ComponentContainer<ChargerEnemy> chargerEnemies;
	ComponentContainer<EnemyBullet> enemyBullets;
	ComponentContainer<Health> healths;
	ComponentContainer<Camera> cameras;
	ComponentContainer<Crosshair> crosshairs;
	ComponentContainer<Weapon> weapons;  
	ComponentContainer<Obstacle> obstacles;
	ComponentContainer<DeathTimer> deathTimers;
	ComponentContainer<InvincibilityTimer> invincibilityTimers;
	ComponentContainer<Gravity> gravities;
	ComponentContainer<Friction> frictions;
	ComponentContainer<Motion> motions;
	ComponentContainer<Collision> collisions;
	ComponentContainer<Player> players;
	ComponentContainer<Bullet> bullets;
	ComponentContainer<Mesh*> meshPtrs;
	ComponentContainer<RenderRequest> renderRequests;
	ComponentContainer<ScreenState> screenStates;
	ComponentContainer<Eatable> eatables;
	ComponentContainer<Deadly> deadlys;
	ComponentContainer<Enemy> enemies;
	ComponentContainer<PatrolBox> patrolBoxes;
	ComponentContainer<Animation> animations;
	ComponentContainer<HUD> huds;
	ComponentContainer<Button> buttons;
	ComponentContainer<Background> backgrounds;
	ComponentContainer<DebugComponent> debugComponents;
	ComponentContainer<vec3> colors;
	ComponentContainer<float> opacities;
	ComponentContainer<Particle> particles;
	ComponentContainer<TriggerBox> tbox;
	ComponentContainer<LevelOut> level_out; 
	ComponentContainer<Timer> timers;
	ComponentContainer<Text> texts;
	ComponentContainer<SpinCoolDown> spinCoolDown;
	ComponentContainer<Grenade> grenades; 
	ComponentContainer<Bounce> bounces;
	ComponentContainer<Explosive> explosives;
	ComponentContainer<AlphaBox> alpha_box;
	ComponentContainer<EndGameTrigger> endGameTriggers;
	ComponentContainer<Collectable> collectables;

	// constructor that adds all containers for looping over them
	ECSRegistry()
	{
		registry_list.push_back(&enemyHealthBars);
		registry_list.push_back(&bossEnemies);
		registry_list.push_back(&boidEnemies);
		registry_list.push_back(&flyerEnemies);
		registry_list.push_back(&chargerEnemies);
		registry_list.push_back(&enemyBullets);
		registry_list.push_back(&healths);
		registry_list.push_back(&cameras);
		registry_list.push_back(&crosshairs);
		registry_list.push_back(&weapons);
		registry_list.push_back(&obstacles);
		registry_list.push_back(&deathTimers);
		registry_list.push_back(&invincibilityTimers);
		registry_list.push_back(&gravities);
		registry_list.push_back(&frictions);
		registry_list.push_back(&motions);
		registry_list.push_back(&collisions);
		registry_list.push_back(&players);
		registry_list.push_back(&bullets);
		registry_list.push_back(&meshPtrs);
		registry_list.push_back(&renderRequests);
		registry_list.push_back(&screenStates);
		registry_list.push_back(&eatables);
		registry_list.push_back(&deadlys);
		registry_list.push_back(&enemies);
		registry_list.push_back(&patrolBoxes);
		registry_list.push_back(&animations);
		registry_list.push_back(&huds);
		registry_list.push_back(&buttons);
		registry_list.push_back(&backgrounds);
		registry_list.push_back(&debugComponents);
		registry_list.push_back(&colors);
		registry_list.push_back(&opacities);
		registry_list.push_back(&tbox);
		registry_list.push_back(&level_out);
		registry_list.push_back(&particles);
		registry_list.push_back(&timers);
		registry_list.push_back(&texts);
		registry_list.push_back(&spinCoolDown);
		registry_list.push_back(&grenades);
		registry_list.push_back(&bounces);
		registry_list.push_back(&explosives);
		registry_list.push_back(&alpha_box);
		registry_list.push_back(&tbox);
		registry_list.push_back(&endGameTriggers);
		registry_list.push_back(&collectables);
	}

	void clear_all_components() {
		for (ContainerInterface* reg : registry_list)
			reg->clear();
	}

	void list_all_components() {
		printf("Debug info on all registry entries:\n");
		for (ContainerInterface* reg : registry_list)
			if (reg->size() > 0)
				printf("%4d components of type %s\n", (int)reg->size(), typeid(*reg).name());
	}

	void list_all_components_of(Entity e) {
		printf("Debug info on components of entity %u:\n", (unsigned int)e);
		for (ContainerInterface* reg : registry_list)
			if (reg->has(e))
				printf("type %s\n", typeid(*reg).name());
	}

	void remove_all_components_of(Entity e) {
		for (ContainerInterface* reg : registry_list)
			reg->remove(e);
	}
};

extern ECSRegistry registry;