#include "dialogueBox.h"

DialogueBox::DialogueBox() {
    box.setFillColor(sf::Color::White);
    box.setPosition({400, 400});
    box.setSize({600,100});
}
DialogueBox::DialogueBox(sf::Vector2f boxSize, sf::Vector2f boxPos, sf::Color boxColor) {
    box.setFillColor(boxColor);
    box.setPosition(boxPos);
    box.setSize(boxSize);
}
void DialogueBox::start(const std::vector<std::string>& v) {
    
}

void DialogueBox::update(float dt) {

}
void DialogueBox::advance() {

}