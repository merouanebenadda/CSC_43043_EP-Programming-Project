#pragma once

#include <cgp/cgp.hpp>

using namespace cgp;

struct UpdateContext {
    vec3 player_position;

    const input_devices* inputs;
};

enum class MoveMode {
    Walk,
    Crouch,
    Run,
    Sprint
};

class Entity {
public:
    // Spatial coordinates
    vec3 position;
    vec3 velocity;
    vec3 orientation; // Euler angles (pitch, yaw, roll)
    vec3 scale;

    // Spatial properties
    float walk_speed;
    float crouch_speed;
    float run_speed;
    float sprint_speed;
    MoveMode current_move_mode;

    // Internal properties
    float health;
    bool is_active;

    // Constructor
    Entity() {
        position = {0.0f, 0.0f, 0.0f};
        velocity = {0.0f, 0.0f, 0.0f};
        orientation = {0.0f, 0.0f, 0.0f};
        scale = {1.0f, 1.0f, 1.0f};
        health = 100.0f;
        is_active = true;
    }
    
    virtual void update(float dt, const UpdateContext& context) = 0;
};