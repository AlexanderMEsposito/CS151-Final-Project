#pragma once
#include <SFML/Graphics.hpp>
#include "../include/weapon.h"
#include "../include/healthbar.h"
#include "../include/renderer.h"
#include "../include/assetManager.h"
#include "../include/animation.h"


class Player {
    public:
        static constexpr float MAX_HEALTH = 100.f;
        // How much bigger the player is drawn than its hitbox (to match the merchant pixel size)
        static constexpr float DRAW_SCALE = 1.4f;

        Player(GameContext& context);
        //Setters
        void setRadius(float r);
        void setVel(sf::Vector2f vel);
        void readyAnimations();

        //Updates
        void handleInput(const sf::Vector2f &mousePos, float &dt);
        void accel(sf::Vector2f a);
        void update(float dt);

        void friction(float dt);

        // Rendering
        void render(Renderer& window);

        //Getter
        sf::Vector2f getVel();
        const sf::Vector2f& getPos() const;
        float getPlayerHealth() const;

        void resetHealth();
        void increaseMaxHealth(float amount);
        float getMaxHealth() const {return maxHealth;}
        
        void heal(float amount);

        void dashUpdate(float &dt);
        void dash();


        void damage(float amount);

        sf::CircleShape playerShape;
        Weapon weapon;

        int money {};

        // Coins closer than this fly to the player. 0 = no magnet until you get the Magnet card
        static constexpr float BASE_MAGNET = 0.f;
        float magnetRange = BASE_MAGNET;


    private:
        //Vectors
        sf::Vector2f vel;
        sf::Vector2f pos;
        sf::Vector2f inputDir;
        //Double
        float playerHealth = 100;
        float maxHealth = 100;

        sf::RectangleShape reloadBar;
        sf::Vector2f reloadBarOffset;

        sf::RectangleShape dashBar;
        sf::Vector2f dashBarOffset;

        // DASH
        float dashTimer = 0.0f;     // counts up to dashWait (cooldown)
        float dashWait = 3.0f;      // seconds between dashes
        bool allowDash = false;

        bool dashing = false;
        float dashTime = 0.0f;      // how long the current dash has lasted
        float dashDuration = 0.18f; // how long a dash lasts
        float dashSpeed = 1700.f;   // speed at the start of a dash
        sf::Vector2f dashDir;       // direction of the current dash
        sf::Vector2f dashVel;       // velocity the dash set last frame

        void updateDash(float dt);

        // TRAIL (faded copies of the player left behind while dashing)
        struct Ghost {
            sf::Vector2f worldPos;  // where the player was in the world
            sf::Vector2f offset;    // where the shape was drawn compared to the screen center
            sf::Vector2f scale;     // so it faces the same way
            float life;             // seconds left before it disappears
        };
        std::vector<Ghost> trail;
        float ghostTimer = 0.0f;
        float ghostLife = 0.25f;
        float ghostSpacing = 0.02f;

        // ANIMATION

        bool facingLeft;
        Animation runAnimation;
        Animation idleAnimation;
        Animation shootAnimation;

        // line below is just for testing please delete if i forget!
        sf::Texture frame = sf::Texture("assets/art/spritesheets/player_idle.png", false, sf::IntRect({0, 0}, {16, 16}));




        GameContext& ctx;
        
};