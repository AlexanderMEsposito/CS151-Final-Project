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
    void build_road();
    void check_house();

    // Render functions
    void render(Renderer& window);
    void renderObjects(Renderer& window);

    void updateObjects(Player& player);

    void cleanup();

    const sf::Vector2f& get_ul_corner() const {return corner_upper_left;}

    std::list<Object>& getObjects();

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
    bool has_house {false};

    bool road_l {false};
    bool road_r {false};
    bool road_u {false};
    bool road_d {false};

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



