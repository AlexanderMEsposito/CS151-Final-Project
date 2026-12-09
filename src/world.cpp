#include "world.h"
#include "constants.h"

#include <algorithm>
#include <cstdlib>

#include "../include/game.h"

Chunk& World::access_chunk_at(int row, int column)
{
    return chunk_data[row][column].initialize(row, column, game, this);
}

Chunk& World::access_chunk_at(const sf::Vector2f& loc)
{
    return access_chunk_at(int(loc.x / Constants::CHUNK_SIZE), int(loc.y / Constants::CHUNK_SIZE));
}

bool World::chunk_exists(int row, int column)
{

    if (chunk_data.count(row) == 0) return false;

    return chunk_data[row].count(column);
}

Object* World::findInteractable(const sf::Vector2f& point)
{
    Object* best = nullptr;
    float bestDist = 0.f;

    for (int row {load_ax}; row <= load_bx; row++)
    {
        for (int column {load_ay}; column <= load_by; column++)
        {
            for (Object& o : access_chunk_at(row, column).getObjects())
            {
                if (o.data.interact == 0 || o.shouldRemove()) continue;

                float dist = (o.getPos() - point).length();
                if (dist < o.data.interact_range && (best == nullptr || dist < bestDist))
                {
                    best = &o;
                    bestDist = dist;
                }
            }
        }
    }
    return best;
}

bool World::merchant_near(int row, int column, int distance) const
{
    for (const sf::Vector2i& m : merchants)
    {
        if (std::abs(m.x - row) < distance && std::abs(m.y - column) < distance) return true;
    }
    return false;
}

void World::add_merchant(int row, int column)
{
    merchants.push_back({row, column});
}

void World::remove_merchant(int row, int column)
{
    merchants.erase(std::remove(merchants.begin(), merchants.end(), sf::Vector2i(row, column)), merchants.end());
}

void World::setOrigin(sf::Vector2f origin)
{
    // Get world origin in terms of chunks (row, column)
    origin_x = int(origin.x / Constants::CHUNK_SIZE);
    origin_y = int(origin.y / Constants::CHUNK_SIZE);

    load_ax = origin_x - load_dist;
    load_ay = origin_y - load_dist;

    load_bx = origin_x + load_dist;
    load_by = origin_y + load_dist;

}

void World::updateChunks()
{
    for (int row {load_ax}; row < load_bx; row++)
    {
        for (int column {load_ay}; column < load_by; column++)
        {
            access_chunk_at(row, column);
        }
    }
}

void World::renderChunks(Renderer& window)
{   
    for (int row {load_ax}; row <= load_bx; row++)
    {
        for (int column {load_ay}; column <= load_by; column++)
        {
            access_chunk_at(row, column).render(window);
        }
    }
}

void World::renderObjects(Renderer& window)
{
    for (int row {load_ax}; row <= load_bx; row++)
    {
        for (int column {load_ay}; column <= load_by; column++)
        {
            access_chunk_at(row, column).renderObjects(window);
        }
    }
}


void World::cleanup()
{
    for (int row {load_ax}; row <= load_bx; row++)
    {
        for (int column {load_ay}; column <= load_by; column++)
        {
            access_chunk_at(row, column).cleanup();
        }
    }
}

void World::update(Player& player)
{
    for (int row {load_ax}; row <= load_bx; row++)
    {
        for (int column {load_ay}; column <= load_by; column++)
        {
            access_chunk_at(row, column).updateObjects(player);
        }
    }
}




void Weapon::fillAmmo()
{
    ammo = data.magazine_size;
}