#pragma once

#include "enemyData.h"
#include "skeletonTemplates.h"

namespace EnemyTypes
{
    constexpr EnemyData normal {
        // Default parameters (see enemyData.h)
    };

    constexpr EnemyData injured {
        .health = 75.f,
        .speed = 100.f,
        .acceleration = 3.f,
    };

    constexpr EnemyData sprinter {
        .health = 125.f,
        .speed = 320.f,
        .acceleration = 3.f,
    };

    constexpr EnemyData drone
    {
        .health = 5000.f,
        .speed = 400.f,
        .acceleration = 5.f,
        .level = 2,
        .damage = 90.f,
        .radius = 140.f,
        .skeleton = &Skeletons::drone,
        .draw_shape = false,
        .boss_ai = true
    };

    constexpr EnemyData strong
    {
        .health = 200.f,
        .speed = 200.f,
        .acceleration = 5.f,
        .level = 2,
        .damage = 50.f,
        .radius = 30.f
    };
};






