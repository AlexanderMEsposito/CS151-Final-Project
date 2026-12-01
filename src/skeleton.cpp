#include "../include/skeleton.h"



Skeleton::Skeleton(const Bone& root): base(root)
{
}


void Skeleton::update()
{
    // Handle bones
}


void Skeleton::draw(Renderer& window)
{
    base.draw(window, pos);
}
