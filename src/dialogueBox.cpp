#include "dialogueBox.h"
#include "constants.h"

DialogueBox::DialogueBox() {
    // White means the texture is drawn in its normal colors
    box.setFillColor(sf::Color::White);
    box.setTexture(&boxTexture);
    box.setSize({Constants::WINDOW_WIDTH - 80, Constants::WINDOW_HEIGHT/5});
    box.setOrigin(box.getGeometricCenter());
    box.setPosition({Constants::WINDOW_WIDTH/2, 932});
    dialogueText.setPosition(box.getPosition() - box.getSize() / 2.f + sf::Vector2f(48, 44));

    dialogueFont.setSmooth(false);
    dialogueText.setFillColor(sf::Color(230, 226, 211));
}
DialogueBox::DialogueBox(sf::Vector2f boxSize, sf::Vector2f boxPos, sf::Color boxColor) {
    box.setFillColor(boxColor);
    box.setPosition(boxPos);
    box.setSize(boxSize);
}
void DialogueBox::start(const std::vector<std::string>& v) {
    if (v.empty()) {
        return;
    }
    while (!lineQueue.empty()) {
        lineQueue.pop();
    }
    for (int i = 0; i < v.size(); i++) {
        lineQueue.push(v[i]);
    }
    active = true;
    advance();
}

void DialogueBox::update(float dt) {

}
void DialogueBox::advance() {
    if (lineQueue.empty()) {
        active = false;
        return;
    }
    line = lineQueue.front();
    lineQueue.pop();
    showingChars = 0;
    dialogueText.setString(line);
}

void DialogueBox::render(Renderer &r) {
    if (!active) {
        return;
    }
    r.draw(box);
    r.draw(dialogueText);
}