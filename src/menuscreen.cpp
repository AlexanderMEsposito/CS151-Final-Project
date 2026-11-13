#include "../include/menuscreen.h"

/**
 * @brief default constructor
 * 
 * @return MenuScreen 
 */
MenuScreen MenuScreen::Menu() {

    initializeButtons();

}





void MenuScreen::handleEvent(const sf::Event& event) {

}



void MenuScreen::update(float dt) {

}


void MenuScreen::draw(sf::RenderWindow& window) const {

}




void MenuScreen::initializeButtons()
{

    playButton.setSize(sf::Vector2f(150.f, 150.f), 30);
    quitButton.setSize(sf::Vector2f(150.f, 150.f), 30);

    playButton.setText(playText);
    quitButton.setText(quitText);




}