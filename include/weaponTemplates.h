#pragma once

#include "weaponData.h"

namespace WeaponTemplates
{

    constexpr WeaponData pistol {
        50,
        500,
        .05f,
        .015f,
        false,
        10,
        10,
        1.5f,
        4.0f
    };

    constexpr WeaponData rifle {
        100,
        500,
        .05f,
        .015f,
        false,
        10,
        10,
        1.5f,
        4.0f
    };

    constexpr WeaponData machineGun {
        40,
        500,
        .05f,
        .015f,
        false,
        30,
        30,
        2.0f,
        4.0f,
        3
    };

    constexpr WeaponData cannon {
        200,
        1000,
        .05f,
        .2f,
        true,
        1,
        1,
        5.0f,
        100.0f,
        .bullet_speed = 3600.f,
        .bullet_size = 10.f
    };

    constexpr WeaponData vulcan {
        10,
        1000,
        .05f,
        .06f,
        true,
        250,
        250,
        5.0f,
        20.0f,
        .bullet_speed = 2400.f,
        .spread = 100.f
    };

    constexpr WeaponData all[] = {
        pistol,     // type 0
        rifle,    // type 1
        machineGun, // type 2
        cannon, // type 3
        vulcan // type 4
    };
};


