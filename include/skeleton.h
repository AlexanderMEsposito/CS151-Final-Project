#pragma once

#include <SFML/Graphics.hpp>
#include "bone.h"
#include "renderer.h"


class Skeleton
{

public:

    Skeleton(const Bone& root);

    // Update (handle physics, positon bones, etc.), Draw (draw all bones to the screen)
    void update();
    void draw(Renderer& window);

private:

    bool valid {false};

    Bone base;

};




