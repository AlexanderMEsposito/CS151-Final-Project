#include "chunk.h"

#include "constants.h"
#include "noise.h"

#include "../include/game.h"
#include "../include/twister.h"
#include "../include/objectTemplates.h"

Chunk::Chunk(int U, int V, Game* owner)
{
    initialize(U, V, owner);
}

Chunk& Chunk::initialize(int U, int V, Game* owner)
{
    if (initialized) return *this;

    game = owner;

    material = owner->getContext().assets.requestTexture("world/grass.png");

    u = U;
    v = V;

    corner_upper_left.x = u * Constants::CHUNK_SIZE;
    corner_upper_left.y = v * Constants::CHUNK_SIZE;

    corner_lower_right.x = (u + 1) * Constants::CHUNK_SIZE;
    corner_lower_right.y = (v + 1) * Constants::CHUNK_SIZE;

    display.setSize({Constants::CHUNK_SIZE, Constants::CHUNK_SIZE});
    display.setFillColor({25, uint8_t(75 + 1 * ((u + v) % 2)), 25});

    generate();

    initialized = true;

    return *this;
}

void Chunk::render(Renderer& window)
{
    display.setPosition(corner_upper_left - window.world_reference);

    window.draw(display);
}

void Chunk::renderObjects(Renderer& window)
{
    for (Object& o : objects)
    {
        o.render(window);
    }
}

void Chunk::updateObjects(Player& player)
{
    for (Object& o : objects)
    {
        o.update(player);
    }
}


void Chunk::generate()
{
    float val = noise(float(u) / 2, float(v) / 2);

    int green = 155 + int(val * 100);

    display.setFillColor({255, uint8_t(green), 255});
    display.setTexture(material);

    // // In one tenth of the chunks
    // if (chance(0.1f))
    // {
    //     // Spawn 2 - 8 enemies in this chunk
    //     game->spawnEnemies(randint(2, 8), corner_upper_left, corner_lower_right);
    // }

    if (chance(0.5f))
    {
        if (chance(.1f))
        {
            // Spawn mine field
            for (int i = randint(1, 12); i > 0; i--)
            {
                // Spawn random landmine in the chunk
                objects.emplace_back(
                    randpoint(corner_upper_left, corner_lower_right), ObjectTemplates::landmine, game->getContext()
                );
            }
        }
        else
        {
            // Spawn random tree in the chunk
            objects.emplace_back(
                randpoint(corner_upper_left, corner_lower_right), ObjectTemplates::tree, game->getContext()
            );
        }
    }
}

sf::Vector2i Chunk::Twist2(int U, int V){

    constexpr int x {469832}, y {3874}, z {982392}, w {12232334};

    constexpr int p {57839}, q {26483};

    constexpr int a {285989}, b {198375};

    constexpr int H {0xffff};

    return {
            ((U * V * y) % x + p) * a % H
        ,
            (((V + U) * w) % z + q) * b % H
    };
}


void Chunk::cleanup()
{
    objects.remove_if([](const Object& o) { return o.shouldRemove(); });
}