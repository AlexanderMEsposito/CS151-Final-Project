#pragma once

#include <SFML/Graphics.hpp>
#include <string_view>

struct ObjectData
{

    sf::Vector2f size;
    std::string_view texture;

    int on_step {}; // 0: nothing, 1: explode, 2: pickup

    int on_pickup {}; // 0: Health, 1: Vulcan

    // Press E near it: 0 = nothing, 1 = pick up the vulcan, 2 = open the merchant shop
    int interact {0};
    float interact_range {150.f}; // how close the player has to be

    // Animation: the texture is a row of frames side by side
    int frames {1};
    float frame_time {0.15f}; // seconds per frame
    

};



