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
        // Each leg has a foot
        {"skeleton/drone/leg2.png", {40.0f, 240.f}, 1, .target_offset={100.f, 0.f}},
        {"skeleton/drone/leg2.png", {40.0f, 240.f}, 2, .target_offset={0.f, 0.f}},
        {"skeleton/drone/leg2.png", {40.0f, 240.f}, 3, .target_offset={100.f, 0.f}},
        {"skeleton/drone/leg2.png", {40.0f, 240.f}, 4, .target_offset={0.f, 0.f}}
    }};

};

