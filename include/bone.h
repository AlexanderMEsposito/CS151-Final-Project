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
    
    sf::Vector2f center {1.0f, .0f};

    sf::Vector2f target_offset = {0.f, 0.f};

    bool link = true; // Controls whether child bones will be placed at the end of this bone.

};


class Bone
{

public:

    Bone();
    Bone(const BoneData& data);

    void load(GameContext& ctx);

    //void draw(Renderer& window, const sf::Vector2f& origin);
    void draw(Renderer& window);

    void setParent(Bone& bone);

    void addChild(Bone* bone);

    void set_rot(float a);
    void set_rot(sf::Angle a);
    float get_rot() {return rot.asDegrees();}

    void point_to(const sf::Vector2f& target);
    void force_connect_to(const sf::Vector2f& target, float amt=1.0f);

    sf::Vector2f& getPos() {return pos;}
    void setPos(const sf::Vector2f& position) {pos = position;}

    sf::Vector2f link_offset();
    sf::Vector2f end();

    BoneData& getData() {return data;}

    // Position in world to draw at
    sf::Vector2f drawpos;

    bool moving = false;

private:

    // Data
    BoneData data;

    // Position in world units, relative to the parent object
    sf::Vector2f pos;

    sf::Angle rot;
    sf::Angle lastRot;

    sf::RectangleShape image;

    std::vector<Bone*> children; 
    Bone* parent {};

};



