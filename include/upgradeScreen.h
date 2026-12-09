#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>
#include "assetManager.h"
#include "GameContext.h"

enum class UpgradeType { Damage, FireRate, Health, Magazine, Reload, NewGun, Magnet };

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
        // magnetWeight: how likely the Magnet card is compared to each other card (1 = same).
        // 10 or more means it's always one of the 3 cards
        void start(bool canGetNewGun, int magnetWeight = 1);
        // Same cards, but they cost coins. E or Escape leaves without buying
        void startShop(int& wallet, int price, bool canGetNewGun, int magnetWeight = 1);

        bool madePick() const {return pickMade;}
        bool isShop() const {return shopMode;}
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
        sf::Text magnetCardText {zombiePixel, "Pulls coins\nfrom farther!", 30};

        bool mouseReleased = false;
        bool active = false;

        // Shop
        bool pickMade = false;
        bool shopMode = false;
        int* wallet = nullptr;
        int price = 0;
        sf::Text shopTitle {zombiePixel, "MERCHANT", 50};
        sf::Text shopHint {zombiePixel, "Click a card to buy it      E to leave", 30};
        sf::Text priceTag {zombiePixel, "", 40};
        sf::Clock brokeFlash; // flashes the prices red when you can't afford it

};