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
#include "../include/renderer.h"
#include "../include/constants.h"


class MenuScreen: public Screen {
    public:
        MenuScreen(){}
        MenuScreen(Renderer& window);
        ~MenuScreen();
        
        virtual void handleEvent(const sf::Event& event) override;
        virtual void update(float dt) override;
        void updateScreen(sf::Vector2f mouseWorld);
        void render(Renderer& window) const override;

        Button& changePlayButton() {return *playButton;};
        

        void initializeButtons();

        // Button getButtonState(Button& button, Button::state state) {button.setState(state);}

       


        Button::state getPlayState();
        Button::state getQuitState();

        void setBackgroundTexture(sf::Texture &text);


    private:
        
      Button* playButton;
      Button* quitButton;
      
      sf::Font helpMe{"assets/fonts/HelpMe.ttf"};
      sf::Text playText{helpMe, "PLAY", 40};
      sf::Text quitText{helpMe, "QUIT", 40};

      
      sf::Texture backgroundTexture{"assets/art/menu/main_menu.png"};
      sf::Sprite background{backgroundTexture};



};