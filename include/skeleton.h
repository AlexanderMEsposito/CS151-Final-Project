#pragma once

#include <SFML/Graphics.hpp>
#include "bone.h"
#include "renderer.h"


class Skeleton
{

public:

    Skeleton();
    Skeleton(const std::vector<BoneData>& data);

    // Update (handle physics, positon bones, etc.), Draw (draw all bones to the screen)
    void update();
    void draw(Renderer& window, const sf::Vector2f& pos);

private:

    bool valid {false};

    std::vector<Bone> bones;

};




