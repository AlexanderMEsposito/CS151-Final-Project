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
        {"skeleton/drone/body.png", {240.f, 320.f}, -1},
        // Four legs
        {"skeleton/drone/leg1.png", {40.0f, 240.f}, 0},
        {"skeleton/drone/leg1.png", {40.0f, 240.f}, 0},
        {"skeleton/drone/leg1.png", {40.0f, 240.f}, 0},
        {"skeleton/drone/leg1.png", {40.0f, 240.f}, 0},
        // Each leg has a foot
        {"skeleton/drone/leg2.png", {40.0f, 240.f}, 1},
        {"skeleton/drone/leg2.png", {40.0f, 240.f}, 2},
        {"skeleton/drone/leg2.png", {40.0f, 240.f}, 3},
        {"skeleton/drone/leg2.png", {40.0f, 240.f}, 4}
    }
    };

};

