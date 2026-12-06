#include "../include/object.h"
#include "../include/objectData.h"

#include "constants.h"

Object::Object(sf::Vector2f spawnpoint, const ObjectData& Template, GameContext& context): data(Template), pos(spawnpoint), ctx(context)
{
    texture = ctx.assets.requestTexture(std::string(data.texture));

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

    float explosion_radius = data.size.x * data.size.y * 49;

    ctx.window.addScreenShake(30000 / (player_delta.length() + 10));

    if (player_delta.lengthSquared() < explosion_radius)
    {
        player.damage(50);
        player.setVel(
            player.getVel() - player_delta.normalized() * 1410.f
        );

        
    }

    for (Enemy& e : ctx.enemies)
    {
        if ((pos - e.getPos() - ctx.window.screen_center).lengthSquared() < explosion_radius)
        {
            e.damage(50);
            e.setVel(
                e.getVel() + (e.getPos() - pos + ctx.window.screen_center).normalized() * 2000.f
            );

        }
    }
}
