#include "button.h"



Button::Button()
{
    // set size
    shape.setSize({100.f, 70.f});
    shape.setOrigin({shape.getSize().x / 2, shape.getSize().y /2});
    shape.setPosition({150.f, 150.f});
    


    // set color 
    shape.setFillColor(sf::Color::Red);

    // remember this is the syntax for enums
    currentState = state::idle;


    
    
    
    // place text in Button center
    // USE .size.x TO ACTUALLY GET IT CENTERED
    text.setOrigin({text.getLocalBounds().size.x / 2.f, text.getLocalBounds().size.y / 2.f});
    text.setPosition({shape.getPosition().x, shape.getPosition().y});
    
    idleColor = sf::Color::Black;
    hoverColor = sf::Color::Magenta;
    

}









/**
 * @brief Construct a new Button::Button object with tons of parameters for a lot of control over what you do
 * 
 * @param size 
 * @param position 
 * @param ButtonColor 
 * @param textDefaultColor 
 * @param textHoverColor 
 * @param txt 
 */
Button::Button(sf::Vector2f size, sf::Vector2f position, sf::Color buttonColor, sf::Color textDefaultColor, sf::Color textHoverColor, sf::Text txt)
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
    text.setOrigin({text.getLocalBounds().size.x / 2.f, text.getLocalBounds().size.y / 2.f});
    text.setPosition({shape.getPosition().x, shape.getPosition().y});

    // set text color
    idleColor = textDefaultColor;
    hoverColor = textHoverColor;
    

}






void Button::setSize(sf::Vector2f size, unsigned int textSize)
{
    shape.setSize({size});
    this->textSize(textSize);


}








Button::~Button()
{



}


/**
 * @brief checks mouse's position over button, changes state of button accordingly
 * 
 * 
 * @param mousePosition 
 */
void Button::update(const sf::Vector2f& mousePosition)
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



Button::state Button::getState()
{
    return currentState;
}







/**
 * @brief it gets the size of the rectangle shape that surrounds the button
 * 
 * @return sf::Vector2f 
 */
sf::Vector2f Button::getSize()
{

    return shape.getSize();
}



/**
 * @brief overloads setPosition to change both   of button and its text
 * 
 * @param position 
 */
void Button::setPosition(sf::Vector2f position)
{

    shape.setPosition(position);
    text.setPosition({shape.getPosition().x / 2, shape.getPosition().y / 2});

}






/**
 * @brief Set the Colors object
 * 
 * @param ButtonColor 
 * @param textDefaultColor 
 * @param textHoverColor 
 */
void Button::setColors(sf::Color buttonColor, sf::Color textDefaultColor, sf::Color textHoverColor)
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
void Button::setText(sf::Font font, const char* text, unsigned int size)
{
    this->text = {font, text, size};


}






/**
 * @brief OVERLOAD sets the button text to another fully initialized text object
 * 
 * @param text 
 */
void Button::setText(sf::Text text)
{
    this->text = text;
}



/**
 * @brief changes size of text in button
 * 
 * @param size 
 */
 
void Button::textSize(unsigned int size)
{

    text.setCharacterSize(size);


}



/**
 * @brief render the button in the window
 * 
 */
void Button::render(Renderer& window)
{

    window.draw(shape);
    window.draw(text);

}



/**
 * @brief change the state of a button
 * 
 * @param state 
 */
void Button::setState(Button::state state)
{
    this->currentState = state;
}