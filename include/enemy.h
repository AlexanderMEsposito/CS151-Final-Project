#pragma once
#include <SFML/Graphics.hpp>
#include "player.h"
#include "healthbar.h"

#include "renderer.h"

#include "weapon.h"

#include "enemyData.h"
#include "skeleton.h"
#include "skeletonTemplates.h"

class Enemy {
    public:

        // ------------------------
        // Constructors

        Enemy(const sf::Vector2f& spawnpoint, GameContext& context);

        // ------------------------
        // Temporary (until draw with texture)
        void setRadius(float r);

        // ------------------------
        // Motion
        void setVel(const sf::Vector2f& v) {vel = v;}

        sf::Vector2f getVel() {return vel;}
        sf::Vector2f getPos() {return pos;}

        /**
         * @brief Adds the given acceleration to the velocity, scaled by delta time.
         * 
         * @param a Acceleration
         */
        void accelerate(const sf::Vector2f& a, float dt);

        // ------------------------
        // Tick
        
        void update(float dt, Player& player);

        // ------

        void friction(float dt);

        // Forces the enemy's speed to be at or below this->speed
        void clampSpeed();

        // Tracks the player and moves in that direction
        void ai(float dt, Player& player);
        bool tick_boss_ai(float dt, Player& player);

        enum AI
        {
            SEARCHING,
            WAITING,
            FIRING1,
            FIRING2,
            CHARGING,
            CIRCLING
        };


        void playsound(const std::string& name, float vol = 1.f);

        // ------------------------
        // Rendering

        sf::CircleShape& getShape() {return temp_shape;}

        void render(Renderer& window);

        void collide(Enemy& other);
        void collidePlayer(Player& player);

        float sqdist(const Enemy& other);

        bool isDead() const;

        void setData(const EnemyData& enemyData);

        void scaleForRound(int roundNumber);
        EnemyData& getData() {return data;}

        const sf::Vector2f& getMoveDir() {return moveDir;}

        void changeDirection();

        void damage(float amt) {data.health -= amt;}

        void point_to(const sf::Vector2f& loc);

        void remove() const;
        
    private:
        // Motion
        sf::Vector2f vel;
        sf::Vector2f pos; // Will default to (0, 0)

        sf::Vector2f moveDir {1.f, 0.f}; // Direction that enemy is moving in
        
        // Data
        EnemyData data;
        float maxHealth {100.0f};

        // Render
        sf::CircleShape temp_shape; // Replace with a texture at some point

        //Objects
        HealthBar healthBar;

        Timer attackTimer;
        Timer sfx_timer {.5f};

        // Animation
        Skeleton skeleton;

        // Game context
        GameContext& ctx;

        // Track behavior
        int ai_mode = AI::SEARCHING;
        sf::Vector2f target = {0.f, 0.f};
        Timer ai_timer {1.f};

public:
        // Weapon, if enemy uses one
        Weapon weapon {5, ctx};  // drone vulcan
        Weapon weapon2 {6, ctx}; // drone cannon
};