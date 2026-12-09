#include "weapon.h"
#include "constants.h"

#include "../include/player.h"

#include "weaponTemplates.h"
#include "twister.h"

//testing
#include <iostream>

// ------------------------ ------------------------ ------------------------
// Constructors

Weapon::Weapon(int type, GameContext& context): ctx(context)
{
    setType(type);
}

void Weapon::setType(int newType)
{
    type = newType;
    data = WeaponTemplates::all[type];
    
    setData(data);

}

void Weapon::refreshTimers()
{
    fire_timer.setDuration(data.duration);
    cooldownTimer.setDuration(data.cooldown);
    reloadTimer.setDuration(data.reload_time);
    burstTimer.setDuration(data.cooldown);
}


// ------------------------ ------------------------ ------------------------

bool Weapon::fire(Player& player, sf::Vector2f mousePos)
{
    if (ammo > 0) {
        if (isReload)
        {
            isReload = false;
        }

        sf::Vector2f diff = (mousePos - player.playerShape.getPosition());
        if (diff.lengthSquared() > 0.f)
        {
            diff = diff.normalized();

            create_bullet(player.getPos() + player.getVel() * .1f, diff, 40.f);
        }
        ammo -= 1;
        return true;
    } else reload(); return false;

}

bool Weapon::fire_npc(const sf::Vector2f& location, const sf::Vector2f& direction, float offset)
{

    if (direction.x == 0 && direction.y == 0) return false;

    if (ammo > 0 && reloadTimer.done()) {
        create_bullet(location, direction, offset);
        
        ammo -= 1;

        if (ammo < 1)
        {
            reloadTimer.restart();
            ammo = data.magazine_size;
        }
        return true;
    } else return false;

}

void Weapon::create_bullet(const sf::Vector2f& location, const sf::Vector2f& direction, float offset)
{

    bullets.emplace_back(location + direction * offset, randnudge(direction * data.bullet_speed, data.spread));
    bullets.back().damage = data.damage;
    bullets.back().pierce = data.pierce;
    bullets.back().setRadius(data.bullet_size);
    ctx.assets.playSound(sfx_fire, .2f);

}

int Weapon::getAmmo() const{
    return ammo;
}
void Weapon::reload() {
    if (isReload == false && ammo < data.magazine_size && firing == false && burstShotsRemaining == 0) {
        isReload = true;
        reloadTimer.restart();
        
        if (chance(.5f))
        {
            ctx.assets.playSound("double-click-reload.mp3");
        }
        else
        {
            ctx.assets.playSound("single-click-reload.mp3");
        }
    }
}
void Weapon::updateMag(float dt, sf::RectangleShape& reloadBar) {
    if (isReload) {
        //std::cout << "dt / reloadTimer: " << dt/reloadTimer << '\n';
        //set length based on fraction of being close to reloading
        reloadBar.setSize({Constants::DEFAULT_RELOAD_SIZE.x * reloadTimer.progress(), reloadBar.getSize().y});
        if (reloadTimer.done()) {
            ammo += data.reload_amount;
            if (ammo >= data.magazine_size) {
                isReload = false;
                ammo = data.magazine_size;
            } else reloadTimer.restart();
        }
    }
}

void Weapon::update(bool left_click, Player& player, sf::Vector2f mousePos)
{
    if (data.burst_size > 1)
    {
        const auto recordShot = [this]()
        {
            firing = true;
            fire_timer.restart();
            cooldownTimer.restart();
        };

        if (left_click && ready)
        {
            ready = false;
            if (burstShotsRemaining == 0 && fire(player, mousePos))
            {
                burstShotsRemaining = data.burst_size - 1;
                burstTimer.setDuration(data.cooldown);
                burstTimer.restart();
                recordShot();
            }
        }

        if (burstShotsRemaining > 0 && burstTimer.done())
        {
            if (fire(player, mousePos))
            {
                --burstShotsRemaining;
                burstTimer.restart();
                recordShot();
            }
            else
            {
                burstShotsRemaining = 0;
            }
        }

        if (!left_click && cooldownTimer.done())
        {
            ready = true;
        }

        if (fire_timer.done())
        {
            firing = false;
        }

        return;
    }

    if (left_click) 
    {
        if (ready)
        {
            ready = false;
            if(fire(player, mousePos)) 
            {
                firing = true;
                fire_timer.restart();
                cooldownTimer.restart();
            }
        }
    }

    if (fire_timer.done())
    {
        firing = false;
    }

    if (cooldownTimer.done() && (data.automatic || !left_click))
    {
        ready = true;
    }
}

void Weapon::render(Renderer& window, sf::RectangleShape& reloadBar)
{

    if (firing)
    {
        window.addScreenShake(data.screen_shake);
    }
    if (isReload) {
        window.draw(reloadBar);
    }
}

std::list<Bullet>& Weapon::getBullets()
{
    return bullets;
}

const std::list<Bullet>& Weapon::getBullets() const
{
    return bullets;
}

void Weapon::setData(const WeaponData& source)
{

    data = source;

    ammo = data.magazine_size;
    refreshTimers();
}