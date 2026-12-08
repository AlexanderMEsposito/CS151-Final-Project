#include "../include/hud.h"
#include "../include/constants.h"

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

}
void HUD::update(float health, float maxHealth, int ammo, int maxAmmo) {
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
}
void HUD::render(Renderer &window) {
    healthBar.render(window);
    window.draw(hpStr);
    window.draw(ammoStr);
    window.draw(bulletsIcon);

}