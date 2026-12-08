#pragma once
#include <SFML/Graphics.hpp>
#include "renderer.h"

class HealthBar {
    public:
        sf::RectangleShape getBorder() const;
        sf::RectangleShape getFill() const;
        void setSize(float width, float height);
        void setOutline(sf::Color color, float thickness);
        void setPosition(sf::Vector2f pos);
        HealthBar();
        void update(float hp, sf::Vector2f entityPos, float offsetH);
        void updateHealth(float hp_ratio);
        void render(Renderer &window);
        void setIsHud(bool b);

    private:
        //Player only
        bool isHud{false};
        bool isRender {false};
        sf::Font Oswald{"assets/fonts/Oswald/Oswald-Medium.ttf"};
        sf::Text hpStr{Oswald};
        //All
        float width, height;
        int outlinepx;
        sf::Color fillColor;
        sf::Color borderColor;
        sf::Vector2f size;
        sf::Vector2f offset;
        sf::RectangleShape border;
        sf::RectangleShape fill;

};