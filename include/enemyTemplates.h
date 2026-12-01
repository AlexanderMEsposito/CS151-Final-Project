#pragma once

#include "enemyData.h"
#include "skeletonTempates.h"

namespace EnemyTypes
{
    constexpr EnemyData normal {
        // Default parameters (see enemyData.h)
    };

    constexpr EnemyData injured {
        .health = 75.f,
        .speed = 100.f,
        .acceleration = 30.f,
    };

    constexpr EnemyData sprinter {
        .health = 125.f,
        .speed = 320.f,
        .acceleration = 30.f,
    };

    constexpr EnemyData drone
    {
        .health = 500.f,
        .speed = 300.f,
        .acceleration = 10.f,
        .level = 2,
        .skeleton = &Skeletons::drone
    };

    constexpr EnemyData all[] = {
        normal,     // type 0
        injured,    // type 1
        sprinter    // type 2
    };
};


