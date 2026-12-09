#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include "assetManager.h"
#include "GameContext.h"

enum class UpgradeType { Damage, FireRate, Health, Magazine, Reload, NewGun };

struct Card {
    sf::Sprite mSprite;
    sf::Text mText;
    sf::FloatRect home;
    float shakeTime = 0;
    UpgradeType type = UpgradeType::Damage;
};

class UpgradeScreen {
    public:
        UpgradeScreen(GameContext& ctx);
        void start(bool canGetNewGun);
        void update(float dt);

        bool isActive() const {return active;};

        void render(Renderer& r);

        UpgradeType getPicked() const;

    private:
        void addCard(const std::string& texture, const sf::Text& text, UpgradeType type);
        GameContext& ctx;

        std::vector<Card> Cards;
        UpgradeType picked;

        sf::Font zombiePixel {"assets/fonts/ZombiePixel.ttf"};
        sf::Text damageCardText {zombiePixel, "Deal more damage!", 30};
        sf::Text healthCardText {zombiePixel, "More health!", 30};
        sf::Text fireRateCardText {zombiePixel, "Shoot mo bullets\nmo fasta!", 30};
        sf::Text reloadCardText {zombiePixel, "Reload mo bullets mo\nfasta!", 30};
        sf::Text magazineCardText {zombiePixel, "hold mo bullets\nin yo gun!", 30};
        sf::Text gunCardText {zombiePixel, "Get a new gun.", 30};

        bool mouseReleased = false;
        bool active = false;

};