#pragma once

#include "weaponData.h"

namespace WeaponTemplates
{

    // Values without a name go in the same order as WeaponData:
    // damage, range, cooldown, duration, automatic, magazine_size,
    // reload_amount, reload_time, screen_shake, burst_size,
    // bullet_speed, spread, bullet_size, pierce
    // Anything left out uses its default from weaponData.h.
    // Named ones like .spread = 100.f can skip ahead in the list.

    constexpr WeaponData pistol {
        50,                   // damage per bullet
        500,                  // range (not used yet)
        .05f,                 // cooldown: seconds between shots
        .015f,                // duration: seconds the screen shakes per shot
        false,                // automatic: true = hold to fire
        10,                   // magazine size
        10,                   // bullets added per reload
        1.5f,                 // reload time in seconds
        4.0f                  // screen shake when firing
    };

    constexpr WeaponData rifle {
        100,                  // damage per bullet
        500,                  // range (not used yet)
        .05f,                 // cooldown: seconds between shots
        .015f,                // duration: seconds the screen shakes per shot
        false,                // automatic: true = hold to fire
        15,                   // magazine size
        15,                   // bullets added per reload
        1.5f,                 // reload time in seconds
        4.0f,                 // screen shake when firing
        .bullet_speed = 6400.f,
        .spread = 0.f
    };

    constexpr WeaponData machineGun {
        40,                   // damage per bullet
        500,                  // range (not used yet)
        .05f,                 // cooldown: seconds between shots
        .015f,                // duration: seconds the screen shakes per shot
        false,                // automatic: true = hold to fire
        30,                   // magazine size
        30,                   // bullets added per reload
        2.0f,                 // reload time in seconds
        4.0f,                 // screen shake when firing
        3                     // burst size: bullets per click
    };

    constexpr WeaponData cannon {
        200,                  // damage per bullet
        1000,                 // range (not used yet)
        .05f,                 // cooldown: seconds between shots
        .2f,                  // duration: seconds the screen shakes per shot
        true,                 // automatic: true = hold to fire
        2,                    // magazine size
        2,                    // bullets added per reload
        4.0f,                 // reload time in seconds
        100.0f,               // screen shake when firing
        .bullet_speed = 900.f, // bullet speed
        .bullet_size = 10.f,  // bullet size
        .pierce = 3           // goes through 3 enemies, stops at the 4th
    };

    constexpr WeaponData vulcan {
        16,                   // damage per bullet
        1000,                 // range (not used yet)
        .05f,                 // cooldown: seconds between shots
        .06f,                 // duration: seconds the screen shakes per shot
        true,                 // automatic: true = hold to fire
        250,                  // magazine size
        250,                  // bullets added per reload
        5.0f,                 // reload time in seconds
        10.0f,                // screen shake when firing
        .bullet_speed = 2400.f, // bullet speed
        .spread = 100.f       // random spread of bullets
    };

    // The drone boss's guns: the old cannon and vulcan stats, so buffing the player's guns
    // doesn't make the boss stronger too
    constexpr WeaponData droneVulcan {
        10, 1000, .05f, .06f, true, 250, 250, 5.0f, 20.0f,
        .bullet_speed = 2400.f,
        .spread = 100.f
    };

    constexpr WeaponData droneCannon {
        200, 1000, .05f, .2f, true, 1, 1, 5.0f, 100.0f,
        .bullet_speed = 900.f,
        .bullet_size = 10.f
    };

    constexpr WeaponData all[] = {
        pistol,     // type 0
        rifle,    // type 1
        machineGun, // type 2
        cannon, // type 3
        vulcan, // type 4 (best gun the player can get)
        droneVulcan, // type 5 (drone only)
        droneCannon  // type 6 (drone only)
    };

    // The New Gun card stops at this type
    constexpr int LAST_PLAYER_GUN = 4;
};


