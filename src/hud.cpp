#include "../include/hud.h"
#include "../include/constants.h"

#include <cmath>

//Default Constructor
HUD::HUD() {
    healthBar.setIsHud(true);
    healthBar.setOutline(sf::Color::Black, 10);
    healthBar.setSize(350, 40);
    pixelFont.setSmooth(false);
    hpStr.setFont(pixelFont);
    hpStr.setFillColor(sf::Color(230, 226, 211));
    hpStr.setOrigin({hpStr.getLocalBounds().getCenter()});
    hpStr.setPosition(Constants::HP_TEXT_POS);
    ammoStr.setFont(pixelFont);
    ammoStr.setFillColor(sf::Color(230, 226, 211));
    ammoStr.setOrigin({hpStr.getLocalBounds().getCenter()});
    ammoStr.setPosition(Constants::AMMO_TEXT_POS);
    bulletsIcon.setScale({4.f, 4.f});
    bulletsIcon.setPosition(Constants::AMMO_ICON_POS);

    coinIcon.setOrigin({8.f, 8.f});
    coinIcon.setPosition({1860.f, 60.f});
    coinStr.setFillColor(sf::Color(250, 214, 120));
    coinStr.setOutlineColor(sf::Color(34, 32, 52));
    coinStr.setOutlineThickness(4.f);

}
void HUD::update(float health, float maxHealth, int ammo, int maxAmmo, int coins) {
    float ratio = health / maxHealth;
    healthBar.setPosition({90,950});
    healthBar.updateHealth(ratio);

    std::string temp;
    temp = std::to_string(static_cast<int>(health));
    temp += " / ";
    temp += std::to_string(static_cast<int>(maxHealth));
    hpStr.setString(temp);

    temp = std::to_string(ammo);
    temp += " / ";
    temp += std::to_string(maxAmmo);
    ammoStr.setString(temp);

    // Right-align the ammo text so it ends just left of the ammo icon, however long the number gets
    sf::FloatRect ab = ammoStr.getLocalBounds();
    ammoStr.setOrigin({ab.position.x + ab.size.x, ab.position.y + ab.size.y / 2.f});
    float iconHeight = bulletsIcon.getGlobalBounds().size.y;
    ammoStr.setPosition({Constants::AMMO_ICON_POS.x - 16.f, std::round(Constants::AMMO_ICON_POS.y + iconHeight / 2.f)});

    // Coins: right-aligned next to the icon
    if (coins > lastCoins) {
        coinPop.restart();
    }
    lastCoins = coins;
    coinStr.setString(std::to_string(coins));
    sf::FloatRect b = coinStr.getLocalBounds();
    coinStr.setOrigin({b.position.x + b.size.x, b.position.y + b.size.y / 2.f});
    coinStr.setPosition({1820.f, 58.f});

    float t = coinPop.getElapsedTime().asSeconds();
    float pop = (t < 0.2f) ? 1.f + 0.35f * (1.f - t / 0.2f) : 1.f;
    coinIcon.setScale({4.f * pop, 4.f * pop});
    coinStr.setScale({pop, pop});
}
void HUD::render(Renderer &window) {
    healthBar.render(window);
    window.draw(hpStr);
    window.draw(ammoStr);
    window.draw(bulletsIcon);
    window.draw(coinIcon);
    window.draw(coinStr);

}