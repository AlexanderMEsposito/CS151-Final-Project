#include "../include/skeleton.h"

Skeleton::Skeleton() {}

Skeleton::Skeleton(const std::vector<BoneData>& data)
{

    bones.reserve(data.size());

    for (const BoneData& d : data)
    {
        bones.emplace_back(d);

        int r = bones.back().getData().root;

        if (r > -1)
        {
            Bone& b = bones[r];
            bones.back().setParent(b);
            b.addChild(&bones.back());
        }
        
    }

}


void Skeleton::update(const sf::Vector2f& position, const sf::Vector2f& direction)
{

    pos = position;
    rot = direction;

    if (bones.empty()) return;

    bones.front().setPos(pos);
    bones.front().set_rot(rot.perpendicular().angle());

    // Handle bones
    if (type == 0)
    {
        quadrupedal_handling();
    }
}

void Skeleton::quadrupedal_handling()
{
    if (bones.size() < 9) return;

    // Assume each leg takes up bones (i + 1, i + 5)
    for (int idx {0}; idx < 4; idx++)
    {
        Bone& thigh = bones[idx + 1];
        Bone& foreleg = bones[idx + 5];


        // Get a target pos in world space
        sf::Vector2f target = thigh.getData().anchor * 3.f + pos + foreleg.getData().target_offset + rot * 300.f;
        
        // Find the location of the foot in world space
        sf::Vector2f foot_pos = foreleg.end();

        // Get difference from foot to target
        sf::Vector2f delta = target - foot_pos;

        // Get dist to target
        float dist = delta.length();

        thigh.setPos(pos + thigh.getData().anchor);

        if (dist > 200.0f)
        {
            // The foreleg should move to the new target position
            foreleg.moving = true;
        }
        else if (dist < 10.0f)
        {
            // The foreleg no longer needs to move
            foreleg.moving = false;
        }

        if (foreleg.moving)
        {
            // Reposition the foreleg so it is in optimal position to step on target
            foreleg.force_connect_to(target, .4f);
        }

        // Now reposition thigh so it connects to the foreleg
        thigh.force_connect_to(foreleg.getPos());


    }

}


void Skeleton::draw(Renderer& window)
{
    if (bones.empty()) return;

    for (Bone& b : bones)
    {
        b.draw(window);
    }
    
}

void Skeleton::load(GameContext& ctx)
{
    for (Bone& b : bones)
    {
        b.load(ctx);
    }
}