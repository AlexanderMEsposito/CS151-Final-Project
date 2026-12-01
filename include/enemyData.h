#pragma once

#include <string>
#include "skeleton.h"
#include "skeletonTempates.h"

// Note: always add new attributes to the end of the list so they don't break constructors in 'enemyTemplates.h'

struct EnemyData
{
    // Health points of the enemy
    float health {100.0f};

    // Maximum square speed the enemy can move
    float speed {220.0f};

    // How quickly the enemy adds velocity to itself
    float acceleration {40.0f};

    // Should control when the enemy is allowed to spawn (if enemies get more difficult over time)
    float level {0};

    // How much health the enemy removes from the player on hit
    float damage {10.0};

    // How long the enemy waits before attacking
    float attackInterval {.8f};

    const Skeleton* skeleton {&Skeletons::normal};

    
};

