/**
 * @file bullet.cpp
 * @author 
 * @brief 
 * 
 * @date 2026-11-05
 * 
 */

 
#include "bullet.h"

Bullet::Bullet(sf::Vector2f position, sf::Vector2f velocity)
    : shape(4.f), previousPosition(position), velocity(velocity)
{
    pos = position;
    trail_end = pos;
    shape.setOrigin(shape.getGeometricCenter());
    shape.setFillColor(sf::Color::Yellow);

    // Create trail blend
    trail[0].color = sf::Color::Yellow;
    trail[1].color = sf::Color::Yellow;
    trail[2].color = sf::Color(0xffff0020);
}

void Bullet::update(float deltaTime)
{
    // Add velocity
    previousPosition = pos;
    pos += velocity * deltaTime;

    direction = pos - previousPosition;

    if (direction.lengthSquared() > 1.f)
    {
        direction = direction.normalized();
    }

    trail_end = pos * .1f + trail_end * .9f;
}

void Bullet::render(Renderer& window)
{

    sf::Vector2f bullet_world_pos = pos + window.screen_center - window.world_reference;

    // Update shape position
    shape.setPosition(bullet_world_pos);
    window.draw(shape);

    sf::Vector2f tangent = direction.perpendicular() * shape.getRadius();

    trail[0].position = bullet_world_pos + tangent;
    trail[1].position = bullet_world_pos - tangent;
    
    trail[2].position = trail_end + window.screen_center - window.world_reference;

    window.draw_verts(trail.data(), 3, sf::PrimitiveType::TriangleStrip);
}

sf::Vector2f Bullet::getPosition() const
{
    return shape.getPosition();
}


float Bullet::getRadius() const
{
    return shape.getRadius();
}

void Bullet::setRadius(float r)
{
    shape.setRadius(r);
}

bool Bullet::colliding(const sf::Vector2f& target_pos, float target_radius)
{
    // Get two deltas
    sf::Vector2f to_target = target_pos - pos;

    if (to_target.lengthSquared() < (target_radius + shape.getRadius()) * (target_radius + shape.getRadius())) return true;

    // Use dot product (cosine) to determine the dist the enemy is along the bullet's path
    float dist_colinear = to_target.dot(direction);

    // Check if the colinear distance is actually in the bullet's path
    if (dist_colinear < 0 || dist_colinear * dist_colinear > (previousPosition - pos).lengthSquared()) return false;

    // Compute the closest point along the bullet's path to the enemy
    sf::Vector2f closest_point = pos + direction * dist_colinear;
    
    // Use the closest point and target pos to find the distance the enemy is from the bullet
    float sqdist = (target_pos - closest_point).lengthSquared();

    // Standard circle collision
    return (sqdist < target_radius * target_radius);

}
