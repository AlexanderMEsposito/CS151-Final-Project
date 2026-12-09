#include "../include/object.h"
#include "../include/objectData.h"

#include "constants.h"
#include "../include/twister.h"
#include "../include/weaponTemplates.h"

#include <algorithm>

Object::Object(sf::Vector2f spawnpoint, const ObjectData& Template, GameContext& context): data(Template), pos(spawnpoint), ctx(context)
{


    std::string tex_str = std::string(data.texture);

    if (tex_str == "tree")
    {
        tex_str = "trees/tree" + std::to_string(randint(1, 12)) + ".png";
    }

    texture = ctx.assets.requestTexture(tex_str);

    shape.setSize(data.size);
    shape.setTexture(texture);
    shape.setOrigin(shape.getGeometricCenter());

    if (data.frames > 1)
    {
        anim_offset = randrange(0.0f, data.frames * data.frame_time);
    }

}


void Object::update(Player& player)
{
    // Already used up, just waiting to be cleaned out of the list
    if (removed) return;

    // Seconds since this object last updated (capped, because far away chunks don't update)
    float dt = std::min(moveClock.restart().asSeconds(), 0.05f);

    // Pickups (coins, mushrooms, the vulcan) have their own, more forgiving check
    if (data.on_step == 2)
    {
        updatePickup(player, dt);
        return;
    }

    if (data.on_step > 0)
    {
        // Check if player stepping on this object
        if ((pos - player.getPos() - ctx.window.screen_center).lengthSquared() < data.size.x * data.size.y)
        {
            if (data.on_step == 1)
            {
                remove();
                explode(player);
            }
        }

        // Check if enemy stepping on this object
        for (Enemy& e : ctx.enemies)
        {
            if ((pos - e.getPos() - ctx.window.screen_center).lengthSquared() < data.size.x * data.size.y)
            {
                if (data.on_step == 1)
                {
                    remove();
                    explode(player);
                }
            }
        }
    }
    

}


/**
 * @brief Pull coins toward the player and pick things up when the player touches them
 */
void Object::updatePickup(Player& player, float dt)
{
    // Where the player is actually drawn: the sprite leans ahead of getPos() by vel / 10
    sf::Vector2f target = player.getPos() + player.getVel() * 0.1f + ctx.window.screen_center;
    sf::Vector2f delta = target - pos;
    float dist = delta.length();

    // Coins fly toward the player once they're inside the magnet range (faster the closer they get)
    if (data.on_pickup == 2 && dist > 0 && dist < player.magnetRange)
    {
        float speed = 400.f + 1200.f * (1.f - dist / player.magnetRange);
        pos += (delta / dist) * std::min(speed * dt, dist);
        dist = (target - pos).length();
    }

    // Picked up when it touches the edge of the player, not only the exact center
    float pickupRange = player.playerShape.getRadius() + std::max(data.size.x, data.size.y) / 2.f;
    if (dist > pickupRange) return;

    remove();

    if (data.on_pickup == 0)
    {
        player.damage(-50);

        if (chance(.5f))
        {
            ctx.assets.playSound("jason.mp3");
        }
        else
        {
            ctx.assets.playSound("eat.mp3");
        }
    }
    else if (data.on_pickup == 1)
    {
        player.weapon.setData(WeaponTemplates::vulcan);
    }
    else if (data.on_pickup == 2)
    {
        player.money += 1;
        ctx.assets.playSound("ding.mp3");
    }
}

void Object::remove()
{
    removed = true;
}

void Object::render(Renderer& window)
{   
    // Animated objects: show one frame of the sprite sheet at a time
    if (data.frames > 1 && texture != 0)
    {
        static sf::Clock animClock;
        int frame = int((animClock.getElapsedTime().asSeconds() + anim_offset) / data.frame_time) % data.frames;
        int w = int(texture->getSize().x) / data.frames;
        int h = int(texture->getSize().y);
        shape.setTextureRect(sf::IntRect({frame * w, 0}, {w, h}));
    }

    shape.setPosition(pos - window.world_reference);
    window.draw(shape);
}


void Object::explode(Player& player)
{

    sf::Vector2f player_delta = (pos - player.getPos() - ctx.window.screen_center);
    float pdlen = player_delta.length();

    if (pdlen == 0) return;

    float explosion_radius = data.size.x * data.size.y * 49;

    ctx.window.addScreenShake(30000 / (pdlen + 10));

    ctx.assets.playSound("boom.mp3", 100 / (pdlen + 10));

    if (pdlen * pdlen < explosion_radius)
    {
        player.damage(2000 / pdlen);
        player.setVel(
            player.getVel() - player_delta * (1410.f / pdlen)
        );

        
    }

    for (Enemy& e : ctx.enemies)
    {
        if ((pos - e.getPos() - ctx.window.screen_center).lengthSquared() < explosion_radius)
        {
            e.damage(150);
            e.setVel(
                e.getVel() + (e.getPos() - pos + ctx.window.screen_center).normalized() * 2000.f
            );

        }
    }
}
