#include "../include/menuscreen.h"

/**
 * @brief default constructor
 * 
 * @return MenuScreen 
 */
MenuScreen MenuScreen::Menu() {

    

}





/**
 * @brief Construct a new Menu Screen:: Menu Screen object
 * 
 */
MenuScreen::MenuScreen(sf::RenderWindow& window)
{
   
    playButton = new Button(sf::Vector2f(window.getSize().x / 8, window.getSize().y / 10), sf::Vector2f(window.getSize().x/6, window.getSize().y - 500), sf::Color::Cyan, sf::Color::Black, sf::Color::Magenta, playText);

    quitButton = new Button(sf::Vector2f(window.getSize().x / 8, window.getSize().y / 10), sf::Vector2f(window.getSize().x/ 6, window.getSize().y - 300), sf::Color::Cyan, sf::Color::Black, sf::Color::Magenta, quitText);
    


}



/**
 * @brief Destroy the Menu Screen:: Menu Screen objectde
 * 
 */
MenuScreen::~MenuScreen()
{
    delete playButton;
    delete quitButton;


}



Button::state MenuScreen::getPlayState()
{

    return playButton->getState();
}


Button::state MenuScreen::getQuitState()
{

    return quitButton->getState();
}



void MenuScreen::handleEvent(const sf::Event& event) {

}



void MenuScreen::update(float dt) {

}





void MenuScreen::updateScreen(sf::Vector2f mouseWorld)
{

    playButton->update(mouseWorld);
    quitButton->update(mouseWorld);

    // for testing only please delete if i haven't already
    if(playButton->getState() == Button::state::clicked)
    {
        playButton->setColors(sf::Color::Green);
    }

}




void MenuScreen::draw(sf::RenderWindow& window) const {

    playButton->render(window);
    quitButton->render(window);

}




void MenuScreen::initializeButtons()
{

    playButton->setSize(sf::Vector2f(150.f, 150.f), 30);
    quitButton->setSize(sf::Vector2f(150.f, 150.f), 30);

    playButton->setText(playText);
    quitButton->setText(quitText);




}