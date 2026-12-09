#include "chunk.h"

#include "constants.h"
#include "noise.h"

#include "../include/game.h"
#include "../include/twister.h"
#include "../include/objectTemplates.h"
#include "../include/world.h"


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
    display.setOrigin(display.getGeometricCenter());

    display_fg.setSize({Constants::CHUNK_SIZE, Constants::CHUNK_SIZE});
    display_fg.setOrigin(display_fg.getGeometricCenter());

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


    if (world != 0)
    {
        check_roads();
        check_house();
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

    if (chance(0.2f))
    {
        objects.emplace_back(
            randpoint(corner_upper_left, corner_lower_right), ObjectTemplates::mushroom, game->getContext()
        );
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

    if (has_house) return;

    // Spawn a road at world center
    if (u == 0 || v == 0)
    {
        road_l = true;
    }

    // Check four adjacent chunks

    bool c_up = world->chunk_exists(u, v - 1);
    bool c_left = world->chunk_exists(u - 1, v);
    bool c_right = world->chunk_exists(u + 1, v);
    bool c_down = world->chunk_exists(u, v + 1);

    // Up
    if (c_up)
    {
        road_u = world->access_chunk_at(u, v - 1).road_d;
    }
    // Down
    if (c_down)
    {
        road_d = world->access_chunk_at(u, v + 1).road_u;
    }
    // Left
    if (c_left)
    {
        road_l = world->access_chunk_at(u - 1, v).road_r;
    }
    // Right
    if (c_right)
    {
        road_r = world->access_chunk_at(u + 1, v).road_l;
    }
    
    // Potentially add new road data
    if (chance(.05f))
    {
        // road_data += 1 << randint(0, 3);

        if (chance(.5f))
        {
            road_u = true;
        }
        if (chance(.5f))
        {
            road_d = true;
        }
        if (chance(.5f))
        {
            road_r = true;
        }
        if (chance(.5f))
        {
            road_l = true;
        }

        if (c_up) {world->access_chunk_at(u, v - 1).check_roads();}
        if (c_down) {world->access_chunk_at(u, v + 1).check_roads();}
        if (c_right) {world->access_chunk_at(u + 1, v).check_roads();}
        if (c_left) {world->access_chunk_at(u - 1, v).check_roads();}
    }

    build_road();
}

void Chunk::build_road()
{
    int road_type = road_l + road_r + road_u + road_d; //hammingweight(road_data);
    
    if (road_type == 1)
    {
        if (road_d) road_u = true;
        else if (road_u) road_d = true;
        else if (road_l) road_r = true;
        else if (road_r) road_l = true;

        road_type = 2;
    }

    // Set texture based on road type
    if (road_type == 4)
    {
        // Plus shape (no rotation, fully symmetric)
        foreground = game->getContext().assets.requestTexture("world/road/plus.png");
    }

    else if (road_type == 3)
    {
        // T shape
        foreground = game->getContext().assets.requestTexture("world/road/tshape.png");

        if (!road_l)
        {
            display_fg.setRotation(sf::degrees(90));
        }
        else if (!road_r)
        {
            display_fg.setRotation(sf::degrees(270));
        }
        else if (!road_u)
        {
            display_fg.setRotation(sf::degrees(180));
        }
    }

    else if (road_type == 2)
    {
        // Could be straight or elbow
        

        if (road_l && road_r)
        {
            // Straight, horizontal
            foreground = game->getContext().assets.requestTexture("world/road/straight.png");
            display_fg.setRotation(sf::degrees(90));
        }

        else if (road_u && road_d)
        {
            // Straight, vertical
            foreground = game->getContext().assets.requestTexture("world/road/straight.png");
        }

        // Check elbow
        else if (road_l && road_u)
        {
            // Straight, horizontal
            foreground = game->getContext().assets.requestTexture("world/road/elbow.png");
        }

        // Check elbow
        else if (road_r && road_u)
        {
            // Straight, horizontal
            foreground = game->getContext().assets.requestTexture("world/road/elbow.png");
            display_fg.setRotation(sf::degrees(90));
        }

        // Check elbow
        else if (road_r && road_d)
        {
            // Straight, horizontal
            foreground = game->getContext().assets.requestTexture("world/road/elbow.png");
            display_fg.setRotation(sf::degrees(180));
        }

        // Check elbow
        else if (road_l && road_d)
        {
            // Straight, horizontal
            foreground = game->getContext().assets.requestTexture("world/road/elbow.png");
            display_fg.setRotation(sf::degrees(270));
        }
    }

    if (road_type > 0)
    {
        has_foreground = true;
        has_road = true;

        display_fg.setTexture(foreground);
    }
}

void Chunk::check_house()
{
    if (has_road) return;

    bool c_up = world->chunk_exists(u, v - 1);
    bool c_left = world->chunk_exists(u - 1, v);
    bool c_right = world->chunk_exists(u + 1, v);
    bool c_down = world->chunk_exists(u, v + 1);

    // Up
    if (c_up)
    {
        road_u = world->access_chunk_at(u, v - 1).has_road;
    }
    // Down
    if (c_down)
    {
        road_d = world->access_chunk_at(u, v + 1).has_road;
    }
    // Left
    if (c_left)
    {
        road_l = world->access_chunk_at(u - 1, v).has_road;
    }
    // Right
    if (c_right)
    {
        road_r = world->access_chunk_at(u + 1, v).has_road;
    }

    if (road_u || road_d || road_l || road_r)
    {
        if (chance(.2f))
        {
            has_house = true;
            has_foreground = true;
            foreground = game->getContext().assets.requestTexture("world/house_fence.png");
            display_fg.setTexture(foreground);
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

std::list<Object>& Chunk::getObjects()
{
    return objects;
}