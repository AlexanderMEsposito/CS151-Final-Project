#include "button.h"



button::button()
{
    // set size
    shape.setSize({100.f, 70.f});
    shape.setOrigin({shape.getSize().x / 2, shape.getSize().y /2});
    shape.setPosition({150.f, 150.f});
    


    // set color 
    shape.setFillColor(sf::Color::Red);

    // remember this is the syntax for enums
    currentState = state::idle;


    
    
    
    // place text in button center
    // USE .size.x TO ACTUALLY GET IT CENTERED
    text.setOrigin({text.getLocalBounds().size.x / 2.f, text.getLocalBounds().size.y / 2.f});
    text.setPosition({shape.getPosition().x, shape.getPosition().y});
    
    idleColor = sf::Color::Black;
    hoverColor = sf::Color::Magenta;
    

}









/**
 * @brief Construct a new button::button object with tons of parameters for a lot of control over what you do
 * 
 * @param size 
 * @param position 
 * @param buttonColor 
 * @param textDefaultColor 
 * @param textHoverColor 
 * @param txt 
 */
button::button(sf::Vector2f size, sf::Vector2f position, sf::Color buttonColor, sf::Color textDefaultColor, sf::Color textHoverColor, sf::Text txt)
{
    // set size
    shape.setSize({size});
    shape.setOrigin({shape.getSize().x / 2, shape.getSize().y /2});
    shape.setPosition({position});
    


    // set color 
    shape.setFillColor(buttonColor);

    // remember this is the syntax for enums
    currentState = state::idle;

    text = txt;
    
    // place text in button center
    text.setOrigin({text.getLocalBounds().position.x / 2, text.getLocalBounds().position.y / 2.f});
    text.setPosition({shape.getPosition().x / 2, shape.getPosition().y / 2});

    // set text color
    idleColor = textDefaultColor;
    hoverColor = textHoverColor;
    

}






void button::setSize(sf::Vector2f size, unsigned int textSize)
{
    shape.setSize({size});
    this->textSize(textSize);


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
 * @brief overloads setPosition to change both   of button and its text
 * 
 * @param position 
 */
void button::setPosition(sf::Vector2f position)
{

    shape.setPosition(position);
    text.setPosition({shape.getPosition().x / 2, shape.getPosition().y / 2});

}






/**
 * @brief Set the Colors object
 * 
 * @param buttonColor 
 * @param textDefaultColor 
 * @param textHoverColor 
 */
void button::setColors(sf::Color buttonColor, sf::Color textDefaultColor, sf::Color textHoverColor)
{
    shape.setFillColor(buttonColor);
    idleColor = textDefaultColor;
    text.setFillColor(textDefaultColor);
    hoverColor = textHoverColor;

    


}



/**
 * @brief OVERLOAD sets the text with a font, a char pointer, and a size for the font
 * 
 * @param size 
 */
void button::setText(sf::Font font, const char* text, unsigned int size)
{
    this->text = {font, text, size};


}






/**
 * @brief OVERLOAD sets the button text to another fully initialized text object
 * 
 * @param text 
 */
void button::setText(sf::Text text)
{
    this->text = text;
}



/**
 * @brief changes size of text in button
 * 
 * @param size 
 */
 
void button::textSize(unsigned int size)
{

    text.setCharacterSize(size);


}



/**
 * @brief render the button in the window
 * 
 */
void button::render(sf::RenderWindow& window)
{

    window.draw(shape);
    window.draw(text);

}