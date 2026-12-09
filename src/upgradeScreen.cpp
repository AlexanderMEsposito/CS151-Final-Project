#include "upgradeScreen.h"
#include "twister.h"
#include <random>
#include <cmath>
#include <algorithm>
#include <vector>

UpgradeScreen::UpgradeScreen(GameContext& context) : ctx(context) {}

void UpgradeScreen::start(bool canGetNewGun, int magnetWeight) {
    Cards.clear();
    mouseReleased = false;
    active = true;
    pickMade = false;
    shopMode = false;
    wallet = nullptr;
    price = 0;

    // Card types to pick from. A card listed more than once is more likely (that's how the magnet gets boosted)
    std::vector<int> options {1, 2, 3, 4, 5};
    for (int w = 0; w < std::min(magnetWeight, 9); w++) {
        options.push_back(6);
    }

    for (int i=0; i < 3; i++) {
        // Magnet guaranteed: it takes the first slot
        if (i == 0 && magnetWeight >= 10) {
            addCard("hud/upgrades/magnet.png", magnetCardText, UpgradeType::Magnet);
            options.erase(std::remove(options.begin(), options.end(), 6), options.end());
            continue;
        }

        //IF SECOND CARD AND CAN GET NEW GUN AND CHANCE IS ROLLED THEN ADD GUN CARD
        if (i == 2 && canGetNewGun && chance(0.5f)) {
            addCard("hud/upgrades/new_gun.png", gunCardText, UpgradeType::NewGun);
            continue;
        }
        int index = randint(0, int(options.size()) - 1);
        int pick = options[index];
        // Take out every copy of it, so the same card can't show up twice
        options.erase(std::remove(options.begin(), options.end(), pick), options.end());

        switch (pick) {
            case 1:
                addCard("hud/upgrades/damage.png", damageCardText, UpgradeType::Damage);
                break;
            case 2:
                addCard("hud/upgrades/fire_rate.png", fireRateCardText, UpgradeType::FireRate);
                break;
            case 3:
                addCard("hud/upgrades/heal.png", healthCardText, UpgradeType::Health);
                break;
            case 4:
                addCard("hud/upgrades/magazine.png", magazineCardText, UpgradeType::Magazine);
                break;
            case 5:
                addCard("hud/upgrades/reload.png", reloadCardText, UpgradeType::Reload);
                break;
            case 6:
                addCard("hud/upgrades/magnet.png", magnetCardText, UpgradeType::Magnet);
                break;
        }
    }
}

void UpgradeScreen::startShop(int& coins, int cost, bool canGetNewGun, int magnetWeight) {
    start(canGetNewGun, magnetWeight);
    shopMode = true;
    wallet = &coins;
    price = cost;
    brokeFlash.restart();
    brokeFlash.stop();
}

void UpgradeScreen::addCard(const std::string& texture, const sf::Text& text, UpgradeType type) {
        sf::Sprite cardSprite(*ctx.assets.requestTexture(texture));
        Card c {cardSprite, text};
        c.type = type;
        c.mSprite.setScale({4.f, 4.f});
        // 500 pixels apart
        sf::Vector2f cardPos {268.f + Cards.size() * 500.f, 250.f};
        c.mSprite.setPosition(cardPos);

        // center the text in the blank panel
        c.mText.setLineAlignment(sf::Text::LineAlignment::Center);
        sf::Vector2f middle = c.mText.getLocalBounds().getCenter();
        c.mSprite.setOrigin({48.f, 68.f});
        c.mSprite.setPosition(cardPos + sf::Vector2f(192.f, 272.f));
        c.home = c.mSprite.getGlobalBounds();
        c.mText.setOrigin({std::round(middle.x), std::round(middle.y)});
        c.mText.setPosition(cardPos + sf::Vector2f(192.f, 452.f));
        Cards.push_back(c);
}

void UpgradeScreen::render (Renderer &r) {
    if (active == false) {
        return;
    }
    for (size_t i = 0; i < Cards.size(); i++) {
        r.draw(Cards[i].mSprite);
        r.draw(Cards[i].mText);
    }

    if (!shopMode) return;

    // Title and hint
    shopTitle.setFillColor(sf::Color(250, 214, 120));
    shopTitle.setOutlineColor(sf::Color(34, 32, 52));
    shopTitle.setOutlineThickness(5.f);
    shopTitle.setOrigin({std::round(shopTitle.getLocalBounds().getCenter().x), 0.f});
    shopTitle.setPosition({960.f, 120.f});
    r.draw(shopTitle);

    shopHint.setFillColor(sf::Color(230, 226, 211));
    shopHint.setOutlineColor(sf::Color(34, 32, 52));
    shopHint.setOutlineThickness(4.f);
    shopHint.setOrigin({std::round(shopHint.getLocalBounds().getCenter().x), 0.f});
    shopHint.setPosition({960.f, 900.f});
    r.draw(shopHint);

    // Price under each card (red for a moment after trying to buy without enough coins)
    bool broke = brokeFlash.isRunning() && brokeFlash.getElapsedTime().asSeconds() < 0.5f;
    bool canAfford = wallet != nullptr && *wallet >= price;
    priceTag.setString(std::to_string(price) + " coins");
    priceTag.setFillColor((broke || !canAfford) ? sf::Color(224, 92, 92) : sf::Color(250, 214, 120));
    priceTag.setOutlineColor(sf::Color(34, 32, 52));
    priceTag.setOutlineThickness(4.f);
    priceTag.setOrigin({std::round(priceTag.getLocalBounds().getCenter().x), 0.f});
    for (size_t i = 0; i < Cards.size(); i++) {
        priceTag.setPosition({Cards[i].home.getCenter().x, Cards[i].home.position.y + Cards[i].home.size.y + 20.f});
        r.draw(priceTag);
    }
}

void UpgradeScreen::update(float dt) {
    if (!sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
        mouseReleased = true;
    }

    // Leave the shop without buying
    if (shopMode && (ctx.window.ePressed() || ctx.window.escapePressed())) {
        active = false;
        return;
    }
    for (size_t i = 0; i < Cards.size(); i++) {
        //Mouse is contained by a card (so hovered)
        if (Cards[i].home.contains(ctx.window.mouse_pos)) {
            Cards[i].shakeTime += dt;
            sf::Angle angle = sf::degrees(std::sin(Cards[i].shakeTime * 20.f) * 2.3f);
            Cards[i].mSprite.setRotation(angle);
            Cards[i].mText.setRotation(angle);
            Cards[i].mText.setPosition(Cards[i].home.getCenter() + sf::Vector2f(0.f, 180.f).rotatedBy(angle));
            //clicked lmb
            if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && mouseReleased) {
                mouseReleased = false;

                if (shopMode) {
                    if (wallet == nullptr || *wallet < price) {
                        brokeFlash.restart(); // not enough coins
                        continue;
                    }
                    *wallet -= price;
                }

                picked = Cards[i].type;
                pickMade = true;
                active = false;
                return;
            }
        } else Cards[i].mSprite.setRotation(sf::degrees(0));
    }
}

UpgradeType UpgradeScreen::getPicked() const {
    return picked;
}