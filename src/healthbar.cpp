#include "healthbar.h"
#include <algorithm>


HealthBar::HealthBar() {
    width = 100;
    height = 10;
    size = {width, height};
    offset = {-50, 50};
    outlinepx = 3;
    //Colors
    fillColor = sf::Color::Red;
    borderColor = sf::Color::Black;
    border.setFillColor(sf::Color::Transparent);
    border.setOutlineColor(borderColor);
    fill.setFillColor(fillColor);
    //Size and shape

    border.setSize(size);
    border.setOutlineThickness(outlinepx);
    fill.setSize(size);
    fill.setOrigin({0, (size.y)/2});
    border.setOrigin({0, (size.y)/2});

}
void HealthBar::update(float ratio, sf::Vector2f entityPos, float offsetH) {
    ratio = std::clamp(ratio, 0.f, 1.f);
    if (ratio < 1) {
        isRender = true;
    } else isRender = false;
    fill.setSize({size.x * ratio, size.y});
    border.setSize({size});
    offset = {(entityPos.x - size.x/2), (entityPos.y + offsetH)};
    border.setPosition(offset);
    fill.setPosition(offset);

}
void HealthBar::updateHealth(float hp_ratio) {
    hp_ratio = std::clamp(hp_ratio, 0.f, 1.f);
    fill.setSize({size.x * hp_ratio, size.y});
    border.setSize({size});
}
void HealthBar::render(Renderer &window) {
    if (!isHud) {
        if (isRender) {
            window.draw(fill);
            window.draw(border);
        }
    } else {
        //is hud so always draw
        window.draw(fill);
        window.draw(border);
    }


}
void HealthBar::setIsHud(bool b) {
    isHud = b;
}
void HealthBar::setSize(float width, float height) {
    size = {width, height};
}
void HealthBar::setOutline(sf::Color color, float thickness) {
    border.setOutlineColor(color);
    border.setOutlineThickness(thickness);
}
void HealthBar::setPosition(sf::Vector2f pos) {
    border.setPosition(pos);
    fill.setPosition(pos);
}
sf::RectangleShape HealthBar::getBorder() const{
    return border;
}
sf::RectangleShape HealthBar::getFill() const{
    return fill;
}