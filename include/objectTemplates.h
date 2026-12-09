#pragma once

#include "objectData.h"
#include <string_view>

namespace ObjectTemplates
{

    constexpr ObjectData tree {
        {200.0f, 200.0f},
        "tree",
        0
    };

    constexpr ObjectData landmine {
        {50.0f, 50.0f},
        "objects/landmine.png",
        1
    };

    constexpr ObjectData mushroom {
        {50.0f, 50.0f},
        "objects/mushroom.png",
        2
    };

    constexpr ObjectData vulcan {
        {40.0f, 240.0f},
        "skeleton/drone/weapon.png",
        2,
        .on_pickup = 1
    };

    constexpr ObjectData money {
        {30.0f, 30.0f},
        "objects/coin.png",
        2,
        .on_pickup = 2
    };

};

