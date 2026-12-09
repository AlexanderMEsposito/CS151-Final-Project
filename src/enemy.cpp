#include "enemy.h"
#include "constants.h"
#include "twister.h"
#include "world.h"

#include "objectTemplates.h"

// Spawn at a specific location
Enemy::Enemy(const sf::Vector2f& spawnpoint, GameContext& context): pos(spawnpoint), ctx(context)
{
    setRadius(data.radius);
    healthBar.setSize(data.radius * 1.4, 0.16*data.radius);
    // temp_shape.setFillColor(sf::Color::Green);

    attackTimer.setDuration(data.attackInterval);

    this->getShape().setScale({1.5, 1.5});
}


void Enemy::setRadius(float r)
{
    temp_shape.setRadius(r);
    healthBar.setSize(data.radius * 1.4, 0.16*data.radius);
    temp_shape.setOrigin(temp_shape.getGeometricCenter());
}

void Enemy::accelerate(const sf::Vector2f& a, float dt)
{
    // Compute new velocity by adding the acceleration
    sf::Vector2f new_vel = vel + a * dt;

    float new_speed = new_vel.lengthSquared();

    // Check if velocity is less than max speed
    if (new_speed <= data.speed_sq || new_speed < vel.lengthSquared())
    {
        // Velocity is acceptable, just be done with it
        vel = new_vel;
        return;
    }

    // Force same speed as before
    vel = new_vel.normalized() * vel.length();
}

void Enemy::update(float dt, Player& player)
{

    ai(dt, player);
    friction(dt);
    changeDirection();
    
    //clampSpeed();

    pos += vel * dt;

    // This should later be calculated once, this line is just temporary
    sf::Vector2f screen_center = {Constants::WINDOW_WIDTH / 2, Constants::WINDOW_HEIGHT / 2};

    temp_shape.setPosition(pos - ctx.window.world_reference + screen_center);
    float ratio = data.health / maxHealth;

    healthBar.update(ratio, temp_shape.getPosition(), data.radius + 20);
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

        sf::Vector2f fricAmt = vel.normalized(); // Get a length 1 vector pointing in same direction of vel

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
        vel /= (rate * .05f + .95f);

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

void Enemy::point_to(const sf::Vector2f& loc)
{
    if (loc == pos) return;
    moveDir = (loc - pos).normalized();
}

void Enemy::ai(float dt, Player& player)
{
    if (data.boss_ai) 
    {
        if (!tick_boss_ai(dt, player)) return;
    }
    else 
    {
        target = player.getPos();
    }

    // Calculate direction to move in
    if ((pos - target).lengthSquared() > 100.f)
    {
        // Face the target
        point_to(target);

        // Accelerate based on move direction
        accelerate(moveDir, dt * data.accel_sq);
    }    
    else
    {
        
    }
        

    
}


bool Enemy::tick_boss_ai(float dt, Player& player)
{
    sf::Vector2f delta = player.getPos() - pos;
    float dist = delta.length();

    if (ai_mode == AI::SEARCHING)
    {
        target = player.getPos();

        if (dist < 1000 && ai_timer.done())
        {
            ai_timer.restart();
            ai_mode = AI::CIRCLING;
            target = randpoint(player.getPos() - sf::Vector2(800.f, 800.f), player.getPos() + sf::Vector2(800.f, 800.f));

            if (chance(.5f))
            {
                playsound("drone/think.mp3");
            }
            else
            {
                playsound("drone/beep.mp3");
            }
        }

        return true;
    }

    if (ai_mode == AI::CIRCLING)
    {
        

        if (chance(dt) && ai_timer.done())
        {
            ai_mode = AI::WAITING;
            ai_timer.restart();
        }

        return true;
    }

    if (ai_mode == AI::WAITING)
    {

        target = player.getPos();
        point_to(target);

        if (chance(dt * .6f) && ai_timer.done())
        {
            ai_timer.restart();

            if (chance(.333f))
            {
                ai_mode = AI::FIRING1;
            }
            else if (chance(.5f))
            {
                ai_mode = AI::FIRING2;
            }
            else
            {
                ai_mode = AI::CHARGING;
                data.speed_sq *= 32;
                target = player.getPos();
                playsound("drone/warn.mp3", .4f);
            }

        }

        return false;
    }

    if (ai_mode == AI::FIRING1)
    {
        target = player.getPos();
        point_to(target);

        if (weapon.fire_timer.done())
        {
            weapon.fire_npc(pos, moveDir, 300.f);
            weapon.fire_timer.restart();
        }

        if (chance(dt * .2f) && ai_timer.done())
        {
            ai_mode = AI::SEARCHING;
            //playsound("drone/beep.mp3");
            ai_timer.restart();
        }

        return false;
    }

    if (ai_mode == AI::FIRING2)
    {

        target = player.getPos();
        point_to(target);

        // Fire once
        weapon2.fire_npc(pos, moveDir, 300.f);
        ai_mode = AI::SEARCHING;
        //playsound("drone/beep.mp3");

        return false;
    }

    if (ai_mode == AI::CHARGING)
    {
        point_to(target);

        sf::Vector2f player_delta = target - pos;
        float pdist = player_delta.length();

        if ((pdist < 100.f || chance(.05f)) && ai_timer.done())
        {
            ai_mode = AI::SEARCHING;
            data.speed_sq = data.speed * data.speed;
            //playsound("drone/beep.mp3");
            ai_timer.restart();
        }
        return true;
    }

    return true;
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
        {
            delta = (other.pos - pos).normalized() * (data.radius / 2.0f);
        }
        else
        {
            // Without moving the enemies apart, they will stick together (velocity isn't enough)
            pos -= delta;
            other.pos += delta;
        }

        // Push the two enemies apart
        vel -= delta;
        other.vel += delta;
    }
}
bool Enemy::isDead() const{
    if (data.health <= 0) {
        remove();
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
            ctx.assets.playSound("punch.mp3");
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





void Enemy::changeDirection()
{
    // sf::Vector2f temp = moveDir.normalized();
    // left
    if(moveDir.x < 0)
    {
        this->getShape().setScale({-1.5, 1.5});
    }

    // right
    else
    {
        this->getShape().setScale({1.5, 1.5});
    }


}


void Enemy::playsound(const std::string& name, float vol)
{
    if (sfx_timer.done())
    {
        sfx_timer.restart();
        ctx.assets.playSound(name, vol);
    }
}


void Enemy::remove() const
{
    if (data.boss_ai)
    {
        ctx.boss_spawned = false;
        ctx.world.access_chunk_at(pos).getObjects().emplace_back(
            pos + ctx.window.screen_center, ObjectTemplates::vulcan, ctx
        );
    }
    else
    {
        ctx.world.access_chunk_at(pos).getObjects().emplace_back(
            pos + ctx.window.screen_center, ObjectTemplates::money, ctx
        );
    }
}
