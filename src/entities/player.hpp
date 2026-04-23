#pragma once

#include "entity.hpp"

class Player : public Entity {
public:
    // Additional player-specific properties


    // Constructor
    Player() : Entity() {
        walk_speed = 2.0f;
        crouch_speed = 1.0f;
        run_speed = 4.0f;
        sprint_speed = 6.0f;
        current_move_mode = MoveMode::Walk;
    }

    void update(float dt, const UpdateContext& context) override;

    float current_speed() const;
};