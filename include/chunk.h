#pragma once

#include <SFML/Graphics.hpp>
#include "../include/object.h"
#include "../include/enemy.h"
#include <list>

class Game; // Forward declaration
class World; // Forward declartion


class Chunk
{

public:

    Chunk() {};
    Chunk(int u, int v, Game* owner, World* wrld);

    Chunk& initialize(int u, int v, Game* owner, World* wrld);

    void check_roads();

    // Render functions
    void render(Renderer& window);
    void renderObjects(Renderer& window);

    void updateObjects(Player& player);

    void cleanup();

    sf::Vector2i Twist2(int U, int V);

private:

    int u {0}, v {0};

    bool initialized {false};

    sf::Vector2f corner_upper_left {0.0f, 0.0f};
    sf::Vector2f corner_lower_right {0.0f, 0.0f};

    // Draw
    sf::RectangleShape display;
    const sf::Texture* material {};
    sf::RectangleShape display_fg;
    const sf::Texture* foreground {};

    bool has_foreground {false};
    bool has_road {false};

    // int road_type = 0;
    // // 0: |   1: L   2: T   3: +
    // int road_dir = 0;
    // // 0: ^   1: >   2: V   3: <

    uint8_t road_data = 0;
    // 0: ^   1: >   2: V   3: <

    // Generation Data
    int biome {0};
    
    void generate();

    // Pointer to game / world
    Game* game {};
    World* world {};

    // Container
    std::list<Object> objects;
    std::list<Enemy> enemies;
};



