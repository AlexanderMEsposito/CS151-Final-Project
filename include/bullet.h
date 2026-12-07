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

private:
    sf::CircleShape shape;
    std::array<sf::Vertex, 3> trail;
    sf::Vector2f pos;
    sf::Vector2f previousPosition;
    sf::Vector2f velocity;

    sf::Vector2f direction;
    sf::Vector2f trail_end;
};

