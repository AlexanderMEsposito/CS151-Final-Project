#pragma once
#include <SFML/Graphics.hpp>
#include "../include/healthbar.h"
#include "renderer.h"

class HUD {

    public:
        HUD();
        void update(float health, float maxHealth, int ammo, int maxAmmo);
        void render(Renderer &window);
    private:
        HealthBar healthBar;
        sf::Texture bullets{"assets/art/hud/ammo.png"};
        sf::Sprite bulletsIcon{bullets};
        sf::Font pixelFont{"assets/fonts/ZombiePixel.ttf"};
        sf::Text hpStr{pixelFont, "-- / --", 40};
        sf::Text ammoStr{pixelFont, "-- / --", 40};

};