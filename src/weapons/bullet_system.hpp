#pragma once
#include "engine/tiny_ecs_registry.hpp"

class BulletSystem{
	static TEXTURE_ASSET_ID bullet_texture_mapping[static_cast<size_t>(BulletType::BULLET_LIST_COUNT)];

public:
	BulletSystem()
	{
		bullet_texture_mapping[static_cast<size_t>(BulletType::LONG_BULLET)] = TEXTURE_ASSET_ID::BULLET_LONG;
		bullet_texture_mapping[static_cast<size_t>(BulletType::SHORT_BULLET)] = TEXTURE_ASSET_ID::BULLET_SHORT;
		bullet_texture_mapping[static_cast<size_t>(BulletType::ROUND_BULLET)] = TEXTURE_ASSET_ID::BULLET_ROUND;
		bullet_texture_mapping[static_cast<size_t>(BulletType::GRENADE)] = TEXTURE_ASSET_ID::GRENADE;
	}

	Entity spawn_bullet(BulletType type, float speed = 400, unsigned int damage = 1);
};

extern BulletSystem bullet_system;



