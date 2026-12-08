#pragma once

#include <SFML/Graphics.hpp>
#include "renderer.h"

// I would like to credit Niall Murray who created
// the "Hunting Season" game for CS151 with help in understanding how to create a button class



class Button
{
    public:


        Button();
        Button(sf::Vector2f size, sf::Vector2f position, sf::Color buttonColor,
             sf::Color textDefaultColor, sf::Color textHoverColor, sf::Text txt);

        enum class state {hovered, clicked, idle};
        
        ~Button();
        void setSize(sf::Vector2f size, unsigned int textSize);
        void update(const sf::Vector2f& mousePosition);
        void render(Renderer& window);
        void setPosition(sf::Vector2f position);
        void setColors(sf::Color buttonColor, sf::Color textDefaultColor = sf::Color::Black, sf::Color textHoverColor=sf::Color::Magenta);
        void setText(sf::Font font, const char* text, unsigned int size);
        void setText(sf::Text);
        void textSize(unsigned int size);


        void setState(Button::state state);

        
        sf::Vector2f getSize();
        state getState();
        // 



    private:
        // size
        sf::Vector2f size{};
        sf::Color buttonColor;

        sf::RectangleShape shape;
        sf::Font Oswald{"assets/fonts/Oswald/Oswald-Medium.ttf"};
        sf::Text text{Oswald, "TEXT", 30};
        sf::Color idleColor;
        sf::Color hoverColor;


        state currentState;


        // 



};