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

        float dashTimer = 0.0f;
        float dashWait = 3.0f;
        bool allowDash = false;

        // ANIMATION

        bool facingLeft;
        Animation runAnimation;
        Animation idleAnimation;
        Animation shootAnimation;

        // line below is just for testing please delete if i forget!
        sf::Texture frame = sf::Texture("assets/art/spritesheets/player_idle.png", false, sf::IntRect({0, 0}, {16, 16}));




        GameContext& ctx;
        
};