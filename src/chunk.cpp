#include "chunk.h"

#include "constants.h"
#include "noise.h"

#include "../include/game.h"
#include "../include/twister.h"
#include "../include/objectTemplates.h"
#include "../include/world.h"

#include <iostream>

Chunk::Chunk(int U, int V, Game* owner, World* wrld)
{
    initialize(U, V, owner, wrld);
}

Chunk& Chunk::initialize(int U, int V, Game* owner, World* wrld)
{
    if (initialized) return *this;

    game = owner;
    world = wrld;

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
    display.setPosition(corner_upper_left - window.world_reference + window.screen_center);

    window.draw(display);


    if (!has_foreground) return;

    display_fg.setPosition(corner_upper_left - window.world_reference + window.screen_center);

    window.draw(display_fg);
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


    if (world != 0) check_roads();

    if (road_data != 0) {has_foreground = true;}

    if (has_foreground)
    {
        display_fg.setTexture(foreground);
        std::cout << "setting fg texture\n";
    }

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


int hammingweight(uint8_t x)
{
    if (x == 0) return 0;
    if (x == 1) return 1;

    return hammingweight(x / 2) + x % 2;
}


void Chunk::check_roads()
{
    // Check four adjacent chunks

    // Up
    if (world->chunk_exists(u, v - 1))
    {
        road_data += world->access_chunk_at(u, v - 1).road_data & 0b0100;
    }
    // Down
    if (world->chunk_exists(u, v + 1))
    {
        road_data += world->access_chunk_at(u, v + 1).road_data & 0b0001;
    }
    // Left
    if (world->chunk_exists(u - 1, v))
    {
        road_data += world->access_chunk_at(u - 1, v).road_data & 0b0010;
    }
    // Right
    if (world->chunk_exists(u + 1, v))
    {
        road_data += world->access_chunk_at(u + 1, v).road_data & 0b1000;
    }
    
    // Potentially add new road data
    if (chance(.2f))
    {
        road_data += 1 << randint(0, 3);
    }

    int road_type = hammingweight(road_data);

    // Ensure no road that does not lead somewhere
    if (road_type == 1)
    {
        int i = 1 << randint(0, 3);

        while (i == road_data)
        {
            i = 1 << randint(0, 3);
        }

        road_data += i;

        road_type = hammingweight(road_data);
    }

    // Set texture based on road type
    if (road_type == 4)
    {
        // Plus shape (no rotation, fully symmetric)
        foreground = game->getContext().assets.requestTexture("world/road/plus.png");
        return;
    }

    if (road_type == 3)
    {
        // T shape
        foreground = game->getContext().assets.requestTexture("world/road/tshape.png");
    }

    if (road_type == 2)
    {
        // Could be straight or elbow
        foreground = game->getContext().assets.requestTexture("world/road/straight.png");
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