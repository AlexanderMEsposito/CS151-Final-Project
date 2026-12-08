#pragma once
#include <string>
#include <queue>
#include <SFML/Graphics.hpp>
#include "renderer.h"


class DialogueBox {
    public:
        DialogueBox();
        DialogueBox(sf::Vector2f boxSize, sf::Vector2f boxPos, sf::Color boxColor);
        void start(const std::vector<std::string>& v);
        void update(float dt);
        void advance();

        bool isActive() const {return active;};

        void render(Renderer& r);

    private:
        //Member Variables
        std::string line;
        std::queue<std::string> lineQueue;

        sf::RectangleShape box;
        sf::Texture boxTexture {"assets/art/hud/dialogue_box.png"};
        sf::Font dialogueFont {"assets/fonts/ZombiePixel.ttf"};
        // Keep the size a multiple of 10 so the font's pixels stay sharp
        sf::Text dialogueText {dialogueFont, "Dialogue Text", 40};

        float showingChars = 0;
        int charsPerSec = 30;

        bool active = false;

};