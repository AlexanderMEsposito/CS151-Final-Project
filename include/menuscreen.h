/**
 * @file menuscreen.h
 * @author The Cool Guys
 * @brief Menu Screen derived from Screen class
 * @version 0.1
 * @date 2026-10-29
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#pragma once
#include "../include/screen.h"
#include "../include/button.h"


class MenuScreen: public Screen {
    public:
        MenuScreen Menu();
        MenuScreen(sf::RenderWindow& window);
        ~MenuScreen();
        
        virtual void handleEvent(const sf::Event& event) override;
        virtual void update(float dt) override;
        void updateScreen(sf::Vector2f mouseWorld);
        virtual void draw(sf::RenderWindow& window) const override;

        void initializeButtons();


        Button::state getPlayState();
        Button::state getQuitState();



    private:
        
        Button* playButton;
        Button* quitButton;
        
        sf::Font helpMe{"assets/fonts/HelpMe.ttf"};
        sf::Text playText{helpMe, "PLAY", 40};
        sf::Text quitText{helpMe, "QUIT", 40};

        // button highScore(); etc.

      // what all does this need?
      /*
        sprites for button
        sprites for background
        is it on
        how are we going to manage whether it is on or off
        will this be run by main, or in the game class? game class
        how will it look?
      */
        
        
        /*
            architecture:
            instantiated in game.h
            updated in game.update
            drawn in game.draw etc.
            load assets in gameLoadAssets
        
        */


};