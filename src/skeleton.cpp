#include "../include/skeleton.h"


Skeleton::Skeleton(): {}

Skeleton::Skeleton(const std::vector<BoneData>& data):
{

    for (const BoneData& d : data)
    {
        bones.emplace_back(d);
    }

}


void Skeleton::update()
{
    // Handle bones
}


void Skeleton::draw(Renderer& window, const sf::Vector2f& pos)
{
    base.draw(window, pos);
}
