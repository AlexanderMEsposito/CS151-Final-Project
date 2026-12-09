#pragma once

#include "skeleton.h"
#include "bone.h"


namespace Skeletons
{

    const Skeleton normal
    {

    };

    // Drone (every size here is 10% bigger than the original)
    const Skeleton drone {{
        // Body
        {"skeleton/drone/body.png", {264.f, 352.f}, -1, .center={1.f, 1.f}, .link=false},
        // Four legs
        {"skeleton/drone/leg1.png", {44.0f, 264.f}, 0, .anchor={66.f, 93.5f}},
        {"skeleton/drone/leg1.png", {44.0f, 264.f}, 0, .anchor={-66.f, 93.5f}},
        {"skeleton/drone/leg1.png", {44.0f, 264.f}, 0, .anchor={66.f, -93.5f}},
        {"skeleton/drone/leg1.png", {44.0f, 264.f}, 0, .anchor={-66.f, -93.5f}},
        // Each leg has a foreleg
        {"skeleton/drone/leg1.png", {44.0f, 220.f}, 1},
        {"skeleton/drone/leg1.png", {44.0f, 220.f}, 2},
        {"skeleton/drone/leg1.png", {44.0f, 220.f}, 3},
        {"skeleton/drone/leg1.png", {44.0f, 220.f}, 4},
        // Each leg has a foot
        {"skeleton/drone/leg2.png", {44.0f, 264.f}, 5, .target_offset={110.f, 110.f}},
        {"skeleton/drone/leg2.png", {44.0f, 264.f}, 6, .target_offset={0.f, 0.f}},
        {"skeleton/drone/leg2.png", {44.0f, 264.f}, 7, .target_offset={110.f, 110.f}},
        {"skeleton/drone/leg2.png", {44.0f, 264.f}, 8, .target_offset={0.f, 0.f}},
        // Cannon
        {"skeleton/drone/weapon.png", {27.5f, 220.f}, 0, .anchor={0.f, 154.f}}
    }};

};

