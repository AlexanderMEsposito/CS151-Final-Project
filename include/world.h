#pragma once

#include "chunk.h"

#include <SFML/Graphics.hpp>
#include "../include/renderer.h"

#include <unordered_map>
#include <vector>

class Game; // Forward declaration

class World
{

public:

    World(Game* owner): game(owner) {};

    void setOrigin(sf::Vector2f origin);
    sf::Vector2f getOrigin() {return sf::Vector2f(origin_x, origin_y);};

    void updateChunks();

    void renderChunks(Renderer& window);
    void renderObjects(Renderer& window);

    void update(Player& player);

    void cleanup();

    Chunk& access_chunk_at(int row, int column);
    Chunk& access_chunk_at(const sf::Vector2f& loc);
    bool chunk_exists(int row, int column);

    // The closest object the player can press E on (nullptr if none are in range)
    Object* findInteractable(const sf::Vector2f& point);

    // Merchant stalls: keeps them spread out
    bool merchant_near(int row, int column, int distance) const;
    void add_merchant(int row, int column);
    void remove_merchant(int row, int column);

private:

    // Player position in chunkspace (if player pos is [1500, 1500] and chunksize is 1000, the origin will be [1, 1])
    int origin_x {};
    int origin_y {};

    // Corners of a quad of the area to load
    int load_ax {};
    int load_ay {};
    int load_bx {};
    int load_by {};

    // Radius around the player in which chunks are loaded
    int load_dist = 2;

    std::unordered_map<int, std::unordered_map<int, Chunk>> chunk_data;

    // Chunks that have a merchant stall
    std::vector<sf::Vector2i> merchants;

    // World should know about the Game object (for enemy spawning, etc.)
    Game* game {};

};

