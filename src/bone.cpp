#include "../include/bone.h"
#include <iostream>

Bone::Bone()
{

}

Bone::Bone(const BoneData& bonedata): 
    data(bonedata)
{

    image.setSize(data.size);
    sf::Vector2f geocenter = image.getGeometricCenter();
    image.setOrigin({geocenter.x * data.center.x, geocenter.y * data.center.y});

}


void Bone::load(GameContext& ctx)
{
    image.setTexture(ctx.assets.requestTexture(std::string(data.texture)));
}


//void Bone::draw(Renderer& window, const sf::Vector2f& origin)
void Bone::draw(Renderer& window)
{
    sf::Angle drawrot = rot * .1f + lastRot * .9f;

    image.setPosition(pos - window.world_reference + window.screen_center);
    image.setRotation(rot);
    lastRot = drawrot;
    window.draw(image);
}

void Bone::setParent(Bone& bone)
{
    // Set the parent to bone
    parent = &bone;
}

void Bone::addChild(Bone* bone)
{
    children.push_back(bone);
}

sf::Vector2f Bone::link_offset()
{
    if (!data.link) return {0, 0};

    return sf::Vector2f(data.size.y, rot).perpendicular();
}

sf::Vector2f Bone::end()
{
    if (!data.link) return pos;

    return sf::Vector2f(data.size.y, rot).perpendicular() + pos;
}

void Bone::set_rot(float a)
{
    rot = sf::degrees(a);
    image.setRotation(rot);
}
void Bone::set_rot(sf::Angle a)
{
    rot = a;
    image.setRotation(rot);
}

void Bone::point_to(const sf::Vector2f& target)
{
    sf::Vector2f delta = target - pos;
    set_rot(delta.angle() + sf::degrees(-90));
}

void Bone::force_connect_to(const sf::Vector2f& target, float amt)
{
    sf::Vector2f delta = target - pos;
    if (delta.x != 0 || delta.y != 0)
    {
        // Position bone so it can reach the target
        float dist = delta.length();
        delta *= (data.size.y / dist) * amt + (1 - amt);
        pos = target - delta;
        // Rotate bone so it connects to the target
        set_rot(delta.angle() + sf::degrees(-90));
    }
}
