#include "../include/bone.h"


Bone::Bone(const std::string texture, const sf::Vector2f size, const std::vector<Bone*>& children, const sf::Vector2f anchor_parent): 
children(childBones),
anchor(anchor_parent)
{

    image.setSize(size);

}


void Bone::load(GameContext& ctx)
{
    image.setTexture(ctx.assets.requestTexture(texture));
}


void Bone::draw(Renderer& window, const sf::Vector2f& origin)
{
    sf::Vector2f drawpos = pos + origin;

    for (Bone* b : children)
    {
        b->draw(window, drawpos);
    }

    window.draw()
}