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
        0,
        .on_pickup = 1,
        .interact = 1,
        .interact_range = 160.f
    };

    constexpr ObjectData merchant {
        {192.0f, 192.0f},
        "objects/merchant_stall.png",
        0,
        .interact = 2,
        .interact_range = 240.f,
        .frames = 8,
        .frame_time = 0.15f
    };

    constexpr ObjectData money {
        {30.0f, 30.0f},
        "objects/coin.png",
        2,
        .on_pickup = 2
    };

};

