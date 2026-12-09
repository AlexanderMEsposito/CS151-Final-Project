#pragma once

#include <SFML/Graphics.hpp>
#include "bone.h"
#include "renderer.h"
#include "timer.h"
#include "GameContext.h"


class Skeleton
{

public:

    Skeleton();
    Skeleton(const std::vector<BoneData>& data);

    // Load the skeleton
    void load(GameContext& ctx);

    // Update (handle physics, positon bones, etc.), Draw (draw all bones to the screen)
    void update(const sf::Vector2f& pos, const sf::Vector2f& direction);
    void draw(Renderer& window);

private:

    bool valid {false};

    int type {0};

    sf::Vector2f pos;
    sf::Vector2f rot;

    std::vector<Bone> bones;

    void quadrupedal_handling();

    Timer walk_timer {.15};
    int walk_idx = 0;

    GameContext* context;
};




