#pragma once

#include <SFML/Graphics.hpp>

// the author of this class would like to credit Niall Murray who created
// the "Hunting Season" game for CS151 with help in understanding how to create a button class



class button
{
    public:
        button();
        button(sf::Vector2f size, sf::Vector2f position, sf::Color color, sf::Text text);
        ~button();
        void update(const sf::Vector2f& mousePosition);
        void render(sf::RenderWindow& window);
        void setPosition(sf::Vector2f position);
        sf::Vector2f getSize();
        // 



    private:
        // size
        sf::Vector2f size{};
        sf::Color buttonColor;

        sf::RectangleShape shape;
        sf::Font Oswald{"assets/fonts/Oswald/Oswald-Medium.ttf"};
        sf::Text text{Oswald, "TEXT", 50};
        sf::Color idleColor;
        sf::Color hoverColor;
        enum class state {
            hovered,
            clicked,
            idle

        };

        state currentState;


        // 



};