#pragma once

#include "skeleton.h"
#include "bone.h"


namespace Skeletons
{

    const Skeleton normal
    {

    };

    const Skeleton drone {{
        // Body
        {"skeleton/drone/body.png", {240.f, 320.f}, -1, .center={1.f, 1.f}, .link=false},
        // Four legs
        {"skeleton/drone/leg1.png", {40.0f, 240.f}, 0, .anchor={60.f, 85.f}},
        {"skeleton/drone/leg1.png", {40.0f, 240.f}, 0, .anchor={-60.f, 85.f}},
        {"skeleton/drone/leg1.png", {40.0f, 240.f}, 0, .anchor={60.f, -85.f}},
        {"skeleton/drone/leg1.png", {40.0f, 240.f}, 0, .anchor={-60.f, -85.f}},
        // Each leg has a foreleg
        {"skeleton/drone/leg1.png", {40.0f, 200.f}, 1},
        {"skeleton/drone/leg1.png", {40.0f, 200.f}, 2},
        {"skeleton/drone/leg1.png", {40.0f, 200.f}, 3},
        {"skeleton/drone/leg1.png", {40.0f, 200.f}, 4},
        // Each leg has a foot
        {"skeleton/drone/leg2.png", {40.0f, 240.f}, 5, .target_offset={100.f, 100.f}},
        {"skeleton/drone/leg2.png", {40.0f, 240.f}, 6, .target_offset={0.f, 0.f}},
        {"skeleton/drone/leg2.png", {40.0f, 240.f}, 7, .target_offset={100.f, 100.f}},
        {"skeleton/drone/leg2.png", {40.0f, 240.f}, 8, .target_offset={0.f, 0.f}},
        // Cannon
        {"skeleton/drone/weapon.png", {25.f, 200.f}, 0, .anchor={0.f, 140.f}}
    }};

};

