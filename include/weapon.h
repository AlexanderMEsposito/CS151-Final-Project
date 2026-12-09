#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <list>

#include "bullet.h"
#include "timer.h"
#include "GameContext.h"

#include "weaponData.h"

// Forward declare
class Player;


class Weapon
{

public:
    // Basic Variables
    // ------------------------

    std::string name {"Weapon"};

    //sf::RectangleShape beam;

    // ------------------------
    // Constructors
    Weapon(int type, GameContext& context);

    // ------------------------
    // Functions
    void updateMag(float dt, sf::RectangleShape& reloadBar);

    bool fire(Player& player, sf::Vector2f mousePos);
    bool fire_npc(const sf::Vector2f& location, const sf::Vector2f& direction, float offset);

    void create_bullet(const sf::Vector2f& location, const sf::Vector2f& direction, float offset);

    void update(bool left_click, Player& player, sf::Vector2f mousePos);

    void fillAmmo(); // used just for reset;

    void render(Renderer& window, sf::RectangleShape& reloadBar);

    void setData(const WeaponData& source);
    void setType(int newType);
    void refreshTimers();
    int getType() const {return type;}

    std::list<Bullet>& getBullets();
    const std::list<Bullet>& getBullets() const;

    WeaponData data;
    
    Timer fire_timer {data.duration};
    Timer cooldownTimer {data.cooldown};

    int getAmmo() const;
    void reload();
    
    bool firing {false};
    bool ready {true};




private:
    //per bullet

    Timer reloadTimer {data.reload_time};
    Timer burstTimer {data.cooldown};

    bool isReload = false;
    int type {0};
    int ammo {0};
    int burstShotsRemaining {0};
    std::list<Bullet> bullets;

    GameContext& ctx;

    std::string sfx_fire = "heavy-gun-fire2.mp3";

};



