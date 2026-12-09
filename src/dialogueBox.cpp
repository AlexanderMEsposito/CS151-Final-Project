#include "dialogueBox.h"
#include "constants.h"

#include <algorithm>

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

// Typewriter effect: reveal the line a few letters at a time
void DialogueBox::update(float dt) {
    if (!active || showingChars >= line.size()) {
        return;
    }

    // Cap dt so a slow first frame (loading) doesn't dump the whole line at once
    dt = std::min(dt, 0.05f);

    showingChars = std::min(showingChars + charsPerSec * dt, float(line.size()));
    dialogueText.setString(line.substr(0, static_cast<std::size_t>(showingChars)));
}

void DialogueBox::advance() {
    // If the line is still typing, the first press finishes it instead of skipping it
    if (active && showingChars < line.size()) {
        showingChars = float(line.size());
        dialogueText.setString(line);
        return;
    }

    if (lineQueue.empty()) {
        active = false;
        return;
    }
    line = lineQueue.front();
    lineQueue.pop();
    showingChars = 0;
    dialogueText.setString("");
}

void DialogueBox::render(Renderer &r) {
    if (!active) {
        return;
    }
    r.draw(box);
    r.draw(dialogueText);
}