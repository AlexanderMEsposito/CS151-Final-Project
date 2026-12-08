#include "../include/menuscreen.h"

/**
 * @brief default constructor
 * 
 * @return MenuScreen 
 */






/**
 * @brief Construct a new Menu Screen:: Menu Screen object
 * 
 */
MenuScreen::MenuScreen(Renderer& window)
{
   // current problem window does not have a getSize function

    unsigned int windowX = window.getWindowSizeX();
    unsigned int windowY = window.getWindowSizeY();

    playButton = new Button(sf::Vector2f(windowX / 8, windowY / 10), sf::Vector2f(windowX/6, windowY - 500), sf::Color::Cyan, sf::Color::Black, sf::Color::Magenta, playText);

    quitButton = new Button(sf::Vector2f(windowX / 8, windowY / 10), sf::Vector2f(windowX/ 6, windowY - 300), sf::Color::Cyan, sf::Color::Black, sf::Color::Magenta, quitText);

    // protects against any dynamic scaling from windows, even though the textures are exactly 1920 x 1080
    background.setScale({Constants::WINDOW_WIDTH / backgroundTexture.getSize().x, Constants::WINDOW_HEIGHT / backgroundTexture.getSize().y});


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



}






void MenuScreen::render(Renderer &window) const {
    window.draw(background);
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





void MenuScreen::setBackgroundTexture(sf::Texture &text)
{
    background.setTexture(text);
}





