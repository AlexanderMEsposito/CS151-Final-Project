#include "enemy.h"
#include "constants.h"

// Spawn at a specific location
Enemy::Enemy(const sf::Vector2f& spawnpoint, GameContext& context): pos(spawnpoint), ctx(context)
{
    setRadius(data.radius);
    healthBar.setSize(70, 8);
    temp_shape.setFillColor(sf::Color::Green);

    attackTimer.setDuration(data.attackInterval);
}


void Enemy::setRadius(float r)
{
    temp_shape.setRadius(r);
    temp_shape.setOrigin(temp_shape.getGeometricCenter());
}

void Enemy::accelerate(const sf::Vector2f& a, float dt)
{
    vel += a * dt;
}

void Enemy::update(float dt, Player& player)
{

    ai(dt, player);

    friction(dt);

    clampSpeed();

    pos += vel * dt;

    // This should later be calculated once, this line is just temporary
    sf::Vector2f screen_center = {Constants::WINDOW_WIDTH / 2, Constants::WINDOW_HEIGHT / 2};

    temp_shape.setPosition(pos - ctx.window.world_reference + screen_center);
    float ratio = data.health / maxHealth;
    healthBar.update(ratio, temp_shape.getPosition());


    skeleton.update(pos, moveDir);
}

void Enemy::scaleForRound(int roundNumber)
{
    const float roundsAfterFirst = static_cast<float>(roundNumber > 1 ? roundNumber - 1 : 0);
    data.health *= 1.0f + 0.10f * roundsAfterFirst;
    data.damage *= 1.0f + 0.05f * roundsAfterFirst;
    maxHealth = data.health;
}

void Enemy::friction(float dt)
{
    if (vel.length() <= dt * Constants::FRICTION)
    {
        vel = {0, 0};
    }
    else
    {

        sf::Vector2f fricAmt = vel.normalized() * -1.0f; // Get a length 1 vector pointing in opposite direction of vel

        vel -= fricAmt * Constants::FRICTION * dt;
    }

}

void Enemy::clampSpeed()
{
    // Get ratio of current speed to desired speed
    float rate = vel.lengthSquared() / data.speed_sq;

    if (rate > 1)
    {
        // Vel should become desired speed
        vel /= rate;

    }
}

void Enemy::render(Renderer& window)
{

    if (data.draw_shape)
    {
        window.draw(temp_shape);
    }
    
    skeleton.draw(window);

    healthBar.render(window);

}

void Enemy::ai(float dt, Player& player)
{
    // Calculate direction to move in
    if (pos != player.getPos())

        // Point towards the player
        moveDir = (player.getPos() - pos).normalized();
    
    else
        // Point nowhere
        moveDir = {0, 0};
        

    // Accelerate based on move direction
    accelerate(moveDir, dt * data.accel_sq);
}

/**
 * @brief Returns the square distance between this enemy and the other
 * 
 * @param other 
 * @return float 
 */
float Enemy::sqdist(const Enemy& other)
{
    return (other.pos - pos).lengthSquared();
}

void Enemy::collide(Enemy& other)
{   
    if (sqdist(other) < data.radius * data.radius)
    {
        // Vector pointing from this enemy to the other enemy
        
        sf::Vector2f delta = {1.0f, 0.0f};

        if (other.pos != pos)
            delta = (other.pos - pos).normalized() * (data.radius / 2.0f);

            

        // Push the two enemies apart
        vel -= delta;
        other.vel += delta;
    }
}
bool Enemy::isDead() const{
    if (data.health <= 0) {
        return true;
    } else return false;
}

/**
 * @brief Tests for collision with the player. Damages the player if there is a collision.
 * 
 * @param player 
 */
void Enemy::collidePlayer(Player& player)
{

    sf::Vector2f delta = player.getPos() - pos;

    if (delta.lengthSquared() < data.radius * data.radius)
    {
        if (delta.lengthSquared() < 1) return;

        // Vector pointing from this enemy to the player
        delta = delta.normalized() * (data.radius / 2.0f);

        // Push the two entities apart
        vel -= delta;
        player.setVel(player.getVel() + delta);

        if (attackTimer.done())
        {
            player.damage(data.damage);
            attackTimer.restart();
        }
    }

}



void Enemy::setData(const EnemyData& enemyData)
{
    data = enemyData;
    maxHealth = data.health;
    skeleton = *data.skeleton;

    setRadius(data.radius);

    skeleton.load(ctx);
}
