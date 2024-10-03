#define GL3W_IMPLEMENTATION
#include <gl3w.h>

// stlib
#include <chrono>
#include <iostream>

// internal
#include "tests.h"

using Clock = std::chrono::high_resolution_clock;

// // Entry point
int main()
{
	test.run_gravity_tests();

	return EXIT_SUCCESS;
}
