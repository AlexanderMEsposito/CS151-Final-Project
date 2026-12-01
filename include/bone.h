#pragma once

#include <vector>
#include <string>
#include <SFML/Graphics.hpp>
#include "renderer.h"
#include "GameContext.h"


class Bone
{

public:

    Bone(const std::string texture, const sf::Vector2f size, const std::vector<Bone*>& children, const sf::Vector2f anchor_parent={0,0});

    void load(GameContext& ctx);

    void draw(Renderer& window, const sf::Vector2f& origin);

private:

    // Position in world units, relative to the parent object
    sf::Vector2f pos;

    sf::Angle rot;

    sf::Vector2f anchor;

    sf::RectangleShape image;

    std::vector<Bone*> children; 

};



