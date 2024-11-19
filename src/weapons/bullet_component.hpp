#pragma once

#include "engine/components.hpp"

enum class BulletType
{
	LONG_BULLET,
	SHORT_BULLET,
	ROUND_BULLET,
	GRENADE,
	BULLET_LIST_COUNT
};

struct Bullet
{
	// having the type here helps save on inserting to a component container since bullets are short-lived objects
	BulletType type = BulletType::LONG_BULLET;
	float speed = 600;
	unsigned int damage = 1;
};