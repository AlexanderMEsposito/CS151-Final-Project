#include "button.h"



button::button()
{
    // set size
    shape.setSize({100.f, 100.f});
    shape.setOrigin({shape.getSize().x / 2, shape.getSize().y /2});
    


    // set color 
    shape.setFillColor(sf::Color::Red);

    // remember this is the syntax for enums
    currentState = state::idle;


    
    
    
    // place text in button center
    text.setOrigin({text.getLocalBounds().position.x / 2, text.getLocalBounds().position.y / 2.f});
    text.setPosition({shape.getPosition().x / 2, shape.getPosition().y / 2});
    idleColor = sf::Color::Black;
    hoverColor = sf::Color::Magenta;
    

}


button::~button()
{



}


/**
 * @brief checks mouse's position over button, changes state of button accordingly
 * 
 * 
 * @param mousePosition 
 */
void button::update(const sf::Vector2f& mousePosition)
{

    if(shape.getGlobalBounds().contains(mousePosition))
    {

        text.setFillColor(hoverColor);
        currentState = state::hovered;
        if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        {
            currentState = state::clicked;
        }
    }
    else
    {
        
        text.setFillColor(idleColor);
        currentState = state::idle;

    }



}



button::state button::getState()
{
    return currentState;
}



/**
 * @brief it gets the size of the rectangle shape that surrounds the button
 * 
 * @return sf::Vector2f 
 */
sf::Vector2f button::getSize()
{

    return shape.getSize();
}



/**
 * @brief sets position of button and its text
 * 
 * @param position 
 */
void button::setPosition(sf::Vector2f position)
{

    shape.setPosition(position);
    text.setPosition({shape.getPosition().x / 2, shape.getPosition().y / 2});

}