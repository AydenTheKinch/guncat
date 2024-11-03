#pragma once

// A simple physics system that moves rigid bodies and checks for collision
class InvincibilitySystem
{
public:
	void step(float elapsed_ms);

	InvincibilitySystem() = default;
};

extern InvincibilitySystem invincibility_system;