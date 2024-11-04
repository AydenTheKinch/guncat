#pragma once

// A simple physics system that moves rigid bodies and checks for collision
class GravitySystem
{
public:
	void step(float elapsed_ms);

	GravitySystem() = default;
};
