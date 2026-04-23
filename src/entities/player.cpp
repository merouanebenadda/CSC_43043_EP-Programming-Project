#include "player.hpp"

using namespace cgp;

void Player::update(float dt, const UpdateContext& context) {
    // Update the current move mode
    if (context.inputs->keyboard.is_pressed(GLFW_KEY_LEFT_SHIFT))
        current_move_mode = MoveMode::Sprint;
    else
        current_move_mode = MoveMode::Walk;

    // Movement logic
    vec3 direction = {0.0f, 0.0f, 0.0f};
    vec3 instant_velocity = {0.0f, 0.0f, 0.0f};

    if (context.inputs->keyboard.is_pressed('z'))
        direction.y += 1.0f;
    if (context.inputs->keyboard.is_pressed('s'))
        direction.y -= 1.0f;
    if (context.inputs->keyboard.is_pressed('q'))
        direction.x -= 1.0f;
    if (context.inputs->keyboard.is_pressed('d'))
        direction.x += 1.0f;

    // Normalize direction and apply speed
    if (norm(direction) > 0.0f) {
        direction = normalize(direction);
        float speed = current_speed();
        instant_velocity = direction * speed;
    }

    // Update position based on velocity
    position += instant_velocity * dt;

}

float Player::current_speed() const {
    switch (current_move_mode) {
        case MoveMode::Walk: return walk_speed;
        case MoveMode::Crouch: return crouch_speed;
        case MoveMode::Run: return run_speed;
        case MoveMode::Sprint: return sprint_speed;
        default: return walk_speed;
    }
}