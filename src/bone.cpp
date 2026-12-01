#include "../include/bone.h"



Bone::Bone()
{

}

Bone::Bone(const BoneData& bonedata): 
    data(bonedata)
{

    image.setSize(data.size);

}


void Bone::load(GameContext& ctx)
{
    image.setTexture(ctx.assets.requestTexture(std::string(data.texture)));
}


void Bone::draw(Renderer& window, const sf::Vector2f& origin)
{
    sf::Vector2f drawpos = pos + origin;

    for (Bone& b : children)
    {
        b.draw(window, drawpos);
    }

    window.draw(image);
}