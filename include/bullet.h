/**
 * @file bullet.h
 * @author 
 * @brief 
 * 
 * @date 2026-11-05
 * 
 */

#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "../include/renderer.h"

class Bullet {
public:
    Bullet(sf::Vector2f position, sf::Vector2f velocity);

    void update(float deltaTime);
    
    void render(Renderer& window);
    sf::Vector2f getPosition() const;
    const sf::Vector2f& getPos() const {return pos;}

    bool colliding(const sf::Vector2f& target_pos, float target_radius);
    
    float getRadius() const;
    void setRadius(float amt);

    float damage {1.f};
    bool remove {false};

    // Enemies this bullet can still go through, and the ones it already hit
    // (so it doesn't hit the same enemy again on the next frame)
    int pierce {0};
    std::vector<const void*> alreadyHit;

private:
    sf::CircleShape shape;
    std::array<sf::Vertex, 3> trail;
    sf::Vector2f pos;
    sf::Vector2f previousPosition;
    sf::Vector2f velocity;

    sf::Vector2f direction;
    sf::Vector2f trail_end;
};

