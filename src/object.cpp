#include "../include/object.h"
#include "../include/objectData.h"

#include "constants.h"
#include "../include/twister.h"
#include "../include/weaponTemplates.h"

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

}


void Object::update(Player& player)
{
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

            if (data.on_step == 2)
            {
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


void Object::remove()
{
    removed = true;
}

void Object::render(Renderer& window)
{   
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
