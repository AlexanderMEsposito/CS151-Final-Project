#pragma once

#include <string>
#include "skeleton.h"
#include "skeletonTemplates.h"

// Note: always add new attributes to the end of the list so they don't break constructors in 'enemyTemplates.h'

struct EnemyData
{
    // Health points of the enemy
    float health {100.0f};

    // Maximum speed the enemy can move
    float speed {220.0f};
    float speed_sq = speed * speed;

    // How quickly the enemy adds velocity to itself
    float acceleration {4.0f};
    float accel_sq = acceleration * 1000;

    // Should control when the enemy is allowed to spawn (if enemies get more difficult over time)
    float level {0};

    // How much health the enemy removes from the player on hit
    float damage {10.0};

    // How long the enemy waits before attacking
    float attackInterval {.8f};

    float radius {20.f};

    const Skeleton* skeleton {&Skeletons::normal};

    bool draw_shape = true;

    bool boss_ai = false;
    
};

