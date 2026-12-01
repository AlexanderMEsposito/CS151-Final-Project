#pragma once

#include <vector>
#include <string>
#include <SFML/Graphics.hpp>
#include "renderer.h"
#include "GameContext.h"
#include "string_view"



struct BoneData
{
    std::string_view texture; // Filepath to texture

    sf::Vector2f size; // Width, height of the bone in pixels

    int root; // Parent bone index

    sf::Vector2f anchor {0.f, 0.f};

};


class Bone
{

public:

    Bone();
    Bone(const BoneData& data);

    void load(GameContext& ctx);

    void draw(Renderer& window, const sf::Vector2f& origin);

private:

    // Data
    BoneData data;

    // Position in world units, relative to the parent object
    sf::Vector2f pos;

    sf::Angle rot;

    sf::RectangleShape image;

    std::vector<Bone> children; 

};



