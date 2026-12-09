#pragma once

#include <SFML/Graphics.hpp>
#include "renderer.h"

#include "objectData.h"

#include "player.h"

#include "GameContext.h"
#include "Enemy.h"

class Object
{

public:

    Object(sf::Vector2f spawnpoint, const ObjectData& data, GameContext& ctx);

    void update(Player& player);
    void render(Renderer& window);

    void explode(Player& player);

    void remove();
    bool shouldRemove() const {return removed;}

    bool entity_within(float range);

    ObjectData data;

    const sf::Vector2f& getPos() const {return pos;}

private:

    bool removed = false;

    // so objects with the same animation don't all move in sync
    float anim_offset {0.0f};

    // time between updates, for moving coins toward the player
    sf::Clock moveClock;

    void updatePickup(Player& player, float dt);

    sf::Vector2f pos;
    sf::Vector2f vel;

    sf::RectangleShape shape;

    const sf::Texture* texture {0};

    GameContext& ctx;

};

