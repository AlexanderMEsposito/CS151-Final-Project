/**
 * @file game.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2026-10-29
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>

#include "player.h"
#include "enemy.h"
#include "menuscreen.h"
#include "hud.h"
#include "constants.h"
#include "button.h"
#include "roundManager.h"
#include "animation.h"
#include "dialogueBox.h"
#include "world.h"
#include "upgradeScreen.h"
#include "renderer.h"
#include "assetManager.h"
#include "GameContext.h"

#include <ctime>

#include <vector>
#include <list>


class Game {
    public:

        // ------------------------
        Game();
        ~Game(){ delete menu;
                 delete gameover;};

        // ------------------------
        // Input

        void handleInput();


        void spawnEnemies(int quantity, const sf::Vector2f& bound_a, const sf::Vector2f& bound_b);


        // ------------------------
        // Menu
        void MenuRun(MenuScreen& menu, bool on);


        // ------------------------
        // Update

        void update();

        // ------

        void updateEnemies();
        void updateTestUI();
        void handleCollisions();
        void cleanup();
        void tick_bullets(std::list<Bullet>& bullets);
        void update_tracker();

        // ------------------------

        void render();
        void applyUpgrade(UpgradeType type);
        bool canGetNewGun();
        int magnetWeight();

        // Press E near the vulcan or the merchant
        void interact(Object& target);
        void drawInteractPrompt();
        void drawEnemies();

        void drawBullets();

        void drawTracker();

        // ------------------------
        // animation


        // ------------------------
        // Initialization / assets

        void loadAssets();

        // ------------------------

        bool running() const;

        // Getter
        GameContext& getContext() {return context;}


        // ------------------------
        void playerDeath();

        bool gameOver = false;

        void reset();

    private:
        
        Renderer window;
        AssetManager assets;
        std::list<Enemy> enemies; // List of all enemies in the world
        World world {this};

        GameContext context {assets, window, enemies, world};
        
        sf::Clock clock;

        DialogueBox dialogueBox{};
        UpgradeScreen upgradeScreen{getContext()};

        // The object the player is close enough to press E on (nullptr if none)
        Object* interactTarget {nullptr};
        int shopPrice {8}; // goes up each time you buy something
        int droneRound {0}; // last round a drone was spawned in

        //ANIMATION [game owns the zombie animation instead of the enemy object so we do not have a ton of copies of frames per zombie]
        Animation zombieRun;
        // Animation zombieAttack

        // Load texture and setup sprite
        sf::Texture cursorTexture{"assets/art/hud/crosshair.png"};
        sf::Sprite cursorSprite{cursorTexture};

        float dt;

        // bool mIsDone;

        //MENU
        MenuScreen* menu;
        MenuScreen* gameover;
        bool menuOn = true;


        Player player {context};

        RoundManager roundManager;

        //HUD
        HUD hud;

        // Assets, these are likely to move somewhere else
        const sf::Font CaveatBrush {"assets/fonts/CaveatBrush-Regular.ttf"};
        sf::Font pixelFont {"assets/fonts/ZombiePixel.ttf"};

        // SFX
        std::string sfx_bullet_hit = "juicy-bullet-impact.mp3";
        std::string sfx_punch = "punch.mp3";

        /*
        const sf::Font Lacquer("assets/fonts/Lacquer-Regular.ttf");
        const sf::Font Mansalva("assets/fonts/Mansalva-Regular.ttf");
        const sf::Font RubikDirt("assets/fonts/RubikDirt-Regular.ttf");
        const sf::Font RubikWetPaint("assets/fonts/RubikWetPaint-Regular.ttf");
        */

        // Temp test ui
        //RIP TEST FONT YOU SERVED WELL
        //sf::Text test_text {CaveatBrush, "Hey this is CaveatBrush", 50};
        //sf::Text round_text {pixelFont, "RoundRoundRound", 40};
        //sf::Text text_vel {CaveatBrush, "---", 30};

        sf::RectangleShape tracker;
        sf::Vector2f enemy_centroid;
        bool show_tracker = false;
};