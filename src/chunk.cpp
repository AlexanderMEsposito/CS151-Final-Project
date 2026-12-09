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


// ------------------------ ROAD NETWORK ------------------------
// Roads are worked out from the chunk's coordinates alone, so it doesn't matter
// what order chunks load in: two neighbors always agree on whether a road crosses
// the edge between them. That's what keeps roads from dead-ending or not lining up.
//
// How it works:
//  - The map is split into blocks of 4 chunks. Each block has exactly one vertical road
//    (a column) and one horizontal road (a row), so roads are 2-6 chunks apart.
//    Column 0 and row 0 are always roads, so the player starts near one.
//  - Between two crossings, a stretch of road can be left out to make corners and T's.
//    Only every other stretch is allowed to be left out, so every crossing keeps at least
//    one road going up/down and one going left/right. That means no dead ends.
namespace RoadNet
{
    constexpr int BLOCK = 4;
    constexpr int MISSING_PERCENT = 30; // chance a stretch of road is left out

    // Different world each game, but the same for the whole game
    unsigned seed()
    {
        static unsigned s = twist();
        return s;
    }

    unsigned hash(int a, int b, int c)
    {
        unsigned h = seed() ^ (unsigned(a) * 73856093u) ^ (unsigned(b) * 19349663u) ^ (unsigned(c) * 83492791u);
        h ^= h >> 13; h *= 0x5bd1e995u; h ^= h >> 15;
        return h;
    }

    // Division that rounds down for negatives too (-1 / 4 = -1, not 0)
    int floordiv(int a, int b)
    {
        return (a >= 0) ? a / b : -((-a + b - 1) / b);
    }

    // axis 0 = vertical roads (columns), axis 1 = horizontal roads (rows)
    int lineIn(int block, int axis)
    {
        int offset = (block == 0) ? 0 : 1 + int(hash(block, axis, 11) % 2);
        return block * BLOCK + offset;
    }

    bool isLine(int i, int axis)
    {
        return i == lineIn(floordiv(i, BLOCK), axis);
    }

    // Which stretch of road a chunk is on: named by the block of the last crossing road before it
    int stretchId(int p, int crossAxis)
    {
        int block = floordiv(p, BLOCK);
        return (p >= lineIn(block, crossAxis)) ? block : block - 1;
    }

    bool stretchOpen(int line, int id, int axis)
    {
        if (((id % 2) + 2) % 2 == 1) return true; // odd stretches always exist
        return hash(line, id, axis + 5) % 100 >= MISSING_PERCENT;
    }

    // Which directions the road in chunk (u, v) goes
    void roadsAt(int u, int v, bool& up, bool& down, bool& left, bool& right)
    {
        up = down = left = right = false;
        bool column = isLine(u, 0);
        bool row = isLine(v, 1);

        if (column && row)
        {
            // A crossing: check the stretch on each side of it
            int vb = floordiv(v, BLOCK);
            int ub = floordiv(u, BLOCK);
            up = stretchOpen(u, vb - 1, 0);
            down = stretchOpen(u, vb, 0);
            left = stretchOpen(v, ub - 1, 1);
            right = stretchOpen(v, ub, 1);
        }
        else if (column)
        {
            up = down = stretchOpen(u, stretchId(v, 1), 0);
        }
        else if (row)
        {
            left = right = stretchOpen(v, stretchId(u, 0), 1);
        }
    }

    bool hasRoad(int u, int v)
    {
        bool a, b, c, d;
        roadsAt(u, v, a, b, c, d);
        return a || b || c || d;
    }

    // Houses go on empty chunks right next to a road
    bool hasHouse(int u, int v)
    {
        if (hasRoad(u, v)) return false;
        bool nextToRoad = hasRoad(u, v - 1) || hasRoad(u, v + 1) || hasRoad(u - 1, v) || hasRoad(u + 1, v);
        return nextToRoad && hash(u, v, 77) % 100 < 20;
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

    if (world != 0)
    {
        try_spawn_merchant();
    }
}

/**
 * @brief true if this chunk is a straight road piece (not a corner, T, or plus)
 */
bool Chunk::straight_road() const
{
    int road_type = road_l + road_r + road_u + road_d;
    return has_road && road_type == 2 && ((road_l && road_r) || (road_u && road_d));
}

/**
 * @brief Maybe put a merchant stall beside the road in this chunk.
 * Rules: only next to straight roads, never close to another merchant,
 * never against a house, and it clears mines/trees/mushrooms out of the way.
 */
void Chunk::try_spawn_merchant()
{
    constexpr float merchantChance = 0.25f;  // chance for each straight road chunk
    constexpr int merchantSpacing = 4;       // min chunks between merchants
    constexpr float roadside = 300.0f;       // distance from road center to stall center
    constexpr float clearRadius = 170.0f;    // objects closer than this to the stall get removed

    if (merchant != nullptr || has_house || !straight_road()) return;
    if (world->merchant_near(u, v, merchantSpacing)) return;
    if (!chance(merchantChance)) return;

    // In object space, the middle of this chunk's road is at the upper left corner plus screen_center
    sf::Vector2f center = corner_upper_left + game->getContext().window.screen_center;
    float along = randrange(-300.0f, 300.0f);
    sf::Vector2f spot;

    if (road_l && road_r)
    {
        // Horizontal road: stall sits above it, counter facing the road
        if (RoadNet::hasHouse(u, v - 1) || RoadNet::hasRoad(u, v - 1)) return;
        spot = center + sf::Vector2f(along, -roadside);
    }
    else
    {
        // Vertical road: pick the left or right side, whichever isn't blocked by a house or another road
        int side = chance(0.5f) ? 1 : -1;
        for (int attempt = 0; attempt < 2; attempt++, side = -side)
        {
            bool blocked = RoadNet::hasHouse(u + side, v) || RoadNet::hasRoad(u + side, v);
            if (!blocked)
            {
                spot = center + sf::Vector2f(side * roadside, along);
                break;
            }
            if (attempt == 1) return;
        }
    }

    // Clear landmines, trees and mushrooms near the stall (in this chunk and the ones around it)
    for (int du = -1; du <= 1; du++)
    {
        for (int dv = -1; dv <= 1; dv++)
        {
            if (!world->chunk_exists(u + du, v + dv) && !(du == 0 && dv == 0)) continue;
            std::list<Object>& list = (du == 0 && dv == 0) ? objects : world->access_chunk_at(u + du, v + dv).getObjects();
            for (Object& o : list)
            {
                if ((o.getPos() - spot).lengthSquared() < clearRadius * clearRadius) o.remove();
            }
        }
    }

    objects.emplace_back(spot, ObjectTemplates::merchant, game->getContext());
    merchant = &objects.back();
    world->add_merchant(u, v);
}


void Chunk::check_roads()
{
    if (has_house) return;

    RoadNet::roadsAt(u, v, road_u, road_d, road_l, road_r);

    build_road();
}

void Chunk::build_road()
{
    int road_type = road_l + road_r + road_u + road_d;

    // Start from no rotation so an old rotation can't stick around
    display_fg.setRotation(sf::degrees(0));

    if (road_type == 4)
    {
        // Plus shape (fully symmetric)
        foreground = game->getContext().assets.requestTexture("world/road/plus.png");
    }
    else if (road_type == 3)
    {
        // T shape (the texture goes up, left and right)
        foreground = game->getContext().assets.requestTexture("world/road/tshape.png");

        if (!road_l) display_fg.setRotation(sf::degrees(90));
        else if (!road_r) display_fg.setRotation(sf::degrees(270));
        else if (!road_u) display_fg.setRotation(sf::degrees(180));
    }
    else if (road_type == 2)
    {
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
        else
        {
            // Corner (the texture goes up and left)
            foreground = game->getContext().assets.requestTexture("world/road/elbow.png");

            if (road_r && road_u) display_fg.setRotation(sf::degrees(90));
            else if (road_r && road_d) display_fg.setRotation(sf::degrees(180));
            else if (road_l && road_d) display_fg.setRotation(sf::degrees(270));
        }
    }

    has_road = road_type > 0;

    if (has_road)
    {
        has_foreground = true;
        display_fg.setTexture(foreground);
    }

    // A stall only belongs next to a straight road
    if (merchant != nullptr && !straight_road())
    {
        merchant->remove();
        merchant = nullptr;
        world->remove_merchant(u, v);
    }
}

void Chunk::check_house()
{
    if (!RoadNet::hasHouse(u, v)) return;

    has_house = true;
    has_foreground = true;
    foreground = game->getContext().assets.requestTexture("world/house_fence.png");
    display_fg.setTexture(foreground);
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