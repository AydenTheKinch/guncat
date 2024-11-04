#pragma once

// A simple physics system that moves rigid bodies and checks for collision
class FrictionSystem
{
public:
	void step(float elapsed_ms);

	FrictionSystem() = default;
};

extern FrictionSystem friction_system;