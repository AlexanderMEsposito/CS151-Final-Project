#include "upgradeScreen.h"
#include "twister.h"
#include <random>
#include <cmath>

UpgradeScreen::UpgradeScreen(GameContext& context) : ctx(context) {}

void UpgradeScreen::start(bool canGetNewGun) {
    Cards.clear();
    mouseReleased = false;
    active = true;

    for (int i=0; i < 3; i++) {
        //IF SECOND CARD AND CAN GET NEW GUN AND CHANCE IS ROLLED THEN ADD GUN CARD
        if (i == 2 && canGetNewGun && chance(0.5f)) {
            addCard("hud/upgrades/new_gun.png", gunCardText, UpgradeType::NewGun);
            continue;
        }
        switch (randint(1, 5)) {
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
        }
    }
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
}

void UpgradeScreen::update(float dt) {
    if (!sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
        mouseReleased = true;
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
                picked = Cards[i].type;
                active = false;
            }
        } else Cards[i].mSprite.setRotation(sf::degrees(0));
    }
}

UpgradeType UpgradeScreen::getPicked() const {
    return picked;
}