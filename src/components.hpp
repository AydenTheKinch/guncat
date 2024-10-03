#pragma once
#include "common.hpp"

struct Motion {
    vec2 position = {0, 0};
    vec2 velocity = {0, 0};
};

struct Gravity {
    float gravity = 1.0f;
    float terminal_velocity = 5.0f;
};