//
// Created by raike on 9/30/2024.
//

#include "tests.h"

#include <iostream>
#include <sstream>

#include "components.hpp"
#include "ecs.hpp"
#include "gravity_system.hpp"
#include "ecs_registry.hpp"

Test test;

template <typename T>
void assert_equal(T actual, T expected)
{
	if(actual != expected)
	{
		std::stringstream ss;

		ss << "Assertion failed expected: " << expected << " got: " << actual;

		throw std::runtime_error(ss.str());
	}
}

// gravity only affects velocity, so we only need to test the velocity
// position is the responsibility of the physics system
void gravity_tests()
{
	ComponentContainer<Gravity> &gravities = registry.gravities;
	ComponentContainer<Motion> &motions = registry.motions;

	GravitySystem gravity_system;

	const Gravity gravity_struct;

	Entity entity1;
	Entity entity2;

	motions.emplace(entity1);
	motions.emplace(entity2);

	gravities.emplace(entity1);
	gravities.emplace(entity2);

	const float gravity_const = gravity_struct.gravity;

	float &y_velocity1 = motions.get(entity1).velocity.y;
	float &y_velocity2 = motions.get(entity2).velocity.y;

	float &y_position1 = motions.get(entity1).position.y;
	float &y_position2 = motions.get(entity2).position.y;

	y_position1 = 5.0f;
	y_position2 = 5.0f;

	assert_equal(y_velocity1, 0.0f);
	assert_equal(y_velocity2, 0.0f);

	gravity_system.step(500);

	assert_equal(y_velocity1, gravity_const * 500 / 1000);
	assert_equal(y_velocity2, gravity_const * 500 / 1000);

	gravity_system.step(1000);

	assert_equal(y_velocity1, gravity_const * 1500 / 1000);
	assert_equal(y_velocity2, gravity_const * 1500 / 1000);

	y_position1 = 0;

	gravity_system.step(1000);

	assert_equal(y_velocity1, 0.0f);
	assert_equal(y_velocity2, gravity_const * 2500 / 1000);

	gravity_system.step(3000);

	assert_equal(y_velocity1, 0.0f);
	assert_equal(y_velocity2, gravity_struct.terminal_velocity);


	gravity_system.step(3000);

	assert_equal(y_velocity1, 0.0f);
	assert_equal(y_velocity2, gravity_struct.terminal_velocity);
}

void Test::run_gravity_tests()
{
	gravity_tests();

	std::cout << "All gravity tests passed" << std::endl;
}

