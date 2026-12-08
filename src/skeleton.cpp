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
    bones.front().set_rot(rot.perpendicular().angle() + sf::degrees(180));

    // Handle bones
    if (type == 0)
    {
        quadrupedal_handling();
    }
}

void Skeleton::quadrupedal_handling()
{
    if (bones.size() < 14) return;

    // Cycle left / right foot walking
    if (walk_timer.done()) 
    {
        walk_timer.restart();
        walk_idx = (walk_idx + 1) % 4;
    }    

    // Assume each leg takes up bones (i + 1, i + 5, i + 9)
    for (int idx {0}; idx < 4; idx ++)
    {
        Bone& thigh = bones[idx + 1];
        Bone& foreleg = bones[idx + 5];
        Bone& foot = bones[idx + 9];


        // Get a target pos in world space
        sf::Vector2f target = thigh.getData().anchor * 4.f + pos + foot.getData().target_offset + rot * 300.f;
        
        // Find the location of the foot in world space
        sf::Vector2f foot_pos = foot.end();

        // Get difference from foot to target
        sf::Vector2f delta = target - foot_pos;

        // Get dist to target
        float dist = delta.length();

        thigh.setPos(pos + thigh.getData().anchor);

        if (dist > 400.0f && idx == walk_idx)
        {
            // The foot should move to the new target position
            foot.moving = true;
        }
        else if (dist < 10.0f)
        {
            // The foot no longer needs to move
            foot.moving = false;
            // Play step sound
            if (context != 0)
            {
                context->assets.playSound("drone/steps/");
            }
        }

        if (foot.moving)
        {
            // Reposition the foreleg so it is in optimal position to step on target
            foot.force_connect_to(target, .4f);
        }

        // Reposition thigh so it connects to the foreleg
        foreleg.force_connect_to(foot.getPos());

        // Now reposition thigh so it connects to the foreleg
        thigh.force_connect_to(foreleg.getPos());

        // Now force the thigh to be anchored to the body
        thigh.setPos(pos + thigh.getData().anchor);

        // Now the foreleg is likely off, so reposition it too
        foreleg.setPos(thigh.end());


    }

    bones[13].set_rot(bones.front().get_rot());
    bones[13].setPos(bones[0].end() + bones[13].getData().anchor.rotatedBy(sf::degrees(bones[13].get_rot())));
    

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

    context = &ctx;

    for (Bone& b : bones)
    {
        b.load(ctx);
    }
}