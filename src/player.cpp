/**
 * @file player.cpp
 * @author The Cool Guys
 * @brief Defines Player class definitions, constructors, etc
 * @version 0.1
 * @date 2026-10-28
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "../include/player.h"
#include "../include/healthbar.h"
#include "../include/constants.h"
#include <algorithm>
#include <cmath>
using std::abs;


Player::Player(GameContext& context): weapon(0, context), ctx(context)
{
    playerHealth = MAX_HEALTH;
    setRadius(30);

    vel = {0, 0};
    playerShape.setPosition({(Constants::WINDOW_WIDTH)/2, (Constants::WINDOW_HEIGHT)/2});

    //RELOAD BAR
    //100 good width for max
    reloadBar.setSize(Constants::DEFAULT_RELOAD_SIZE);
    dashBar.setSize({5, 4});
    reloadBarOffset = {-1 * (reloadBar.getSize().x / 2.f), Constants::RELOAD_BAR_Y_MARGIN};
    dashBarOffset = {-15, -20};
    
    reloadBar.setFillColor(sf::Color::White);
    reloadBar.setOrigin({0, reloadBar.getSize().y / 2});

    dashBar.setFillColor(sf::Color::White);


    readyAnimations();
}


void Player::setRadius(float r) {
    playerShape.setRadius(r);
    playerShape.setOrigin(playerShape.getGeometricCenter());
}


void Player::setVel(sf::Vector2f v) {
    vel = v;
}


void Player::update(float dt) {

    if (inputDir.x != 0 || inputDir.y != 0) // Only check if there is player input
    {
        inputDir = inputDir.normalized();
        inputDir *= Constants::PLAYER_ACCEL * dt;

        // // moving animation
        runAnimation.update(dt);
        this->playerShape.setTexture(&(runAnimation.getTexture()));
    }
    dashUpdate(dt);

    // update idle animation
    idleAnimation.update(dt);


    accel(inputDir); // Accelerate from the player input
    friction(dt); // Apply friction every update

    pos += vel * dt;

    playerShape.setPosition({(Constants::WINDOW_WIDTH)/2 + vel.x / 10, (Constants::WINDOW_HEIGHT)/2 + vel.y / 10});
    //updates mag and reloadBar
    weapon.updateMag(dt, reloadBar);
    //update reloadBar position after updated length
    reloadBar.setPosition(playerShape.getPosition() + reloadBarOffset);
    dashBar.setPosition(playerShape.getPosition() + dashBarOffset);

  

}



void Player::handleInput(const sf::Vector2f &mousePos, float &dt) {
    //reset input dir per tick
    inputDir = {0, 0};

    // // idle animation
    // write test!!!!!!!! how do we even know if current has anything in it?????
   
    this->playerShape.setTexture(&idleAnimation.getTexture());

    //Process input
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        // Dir Up
        inputDir += {0, -1};
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        // Dir Down
        inputDir += {0, 1};
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        // Dir Left
        inputDir += {-1, 0};

        // flip the player left
        this->playerShape.setScale({-1.f, 1.f});
        
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        // Dir Right
        inputDir += {1, 0};

        // flip the player right
        this->playerShape.setScale({1.f, 1.f});
 
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R)) {
        //player.animate(reload)
        weapon.reload();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
    {
        dash();
    }

    weapon.update(sf::Mouse::isButtonPressed(sf::Mouse::Button::Left), *this, mousePos);
    
}
void Player::friction(float dt)
{
    if (vel.length() <= (dt * Constants::FRICTION))
    {
        vel = {0, 0};
    } else
    {
        vel -= (vel.normalized() * (dt * Constants::FRICTION));
    }
}

/**
 * @brief Accel takes a of a given frame and checks if adding that acceleration to current velocity would surpass MAX_SPEED; then it will sum it!
 * 
 * @param a Acceleration summed over a single game frame (in pixels)
 */
void Player::accel(sf::Vector2f a) {

    // Compute new velocity by adding the acceleration
    sf::Vector2f new_vel = vel + a;

    // Check if velocity is less than max speed
    if (new_vel.lengthSquared() <= Constants::MAX_SPEED_SQ)
    {
        // Velocity is acceptable, just be done with it
        vel = new_vel;
        return;
    }

    // In this case, the acceleration causes the player to accelerate past max speed
    // so we should force vel to keep the same speed it had before
    vel = new_vel.normalized() * vel.length();
}
sf::Vector2f Player::getVel() {
    return vel;
}

const sf::Vector2f& Player::getPos() const
{
    return pos;
}
float Player::getPlayerHealth() const{
    return playerHealth;
}
void Player::render(Renderer& window)
{
    window.draw(playerShape);
    if(allowDash == true)
    {
        window.draw(dashBar);
    }
    
    weapon.render(window, reloadBar);
}

void Player::damage(float amount)
{
    playerHealth -= amount;

    if (playerHealth > MAX_HEALTH)
    {
        playerHealth = MAX_HEALTH;
    }
}

void Player::heal(float amount)
{
    playerHealth = std::min(MAX_HEALTH, playerHealth + amount);
}





/**
 * @brief to be used in the constructor to instantiate and prepare all animations at the game's beginning, uses
 * src/assetManager to prepare
 * 
 */
void Player::readyAnimations()
{
    

    // idle
    int xCounter = 0;
    std::vector<sf::Texture> idleFrames;
    for(int counter = 0; counter < 6; counter++)
    {
        sf::Texture frame("assets/art/spritesheets/player_idle.png", false, sf::IntRect({xCounter, 0}, {16, 16}));
        xCounter += 16;
        idleFrames.push_back(frame);
    }


    idleAnimation = Animation(0.96f, {
        animFrame(0.80f, idleFrames[5]),
        animFrame(0.64f, idleFrames[4]),
        animFrame(0.48f, idleFrames[3]),
        animFrame(0.32f, idleFrames[2]),
        animFrame(0.16f, idleFrames[1]),
        animFrame(0.0f, idleFrames[0])});



    // run
    
    xCounter = 0;
    std::vector<sf::Texture> runFrames;
    for(int counter = 0; counter < 4; counter++)
    {
        sf::Texture frame("assets/art/spritesheets/player_run.png", false, sf::IntRect({xCounter, 0}, {16, 16}));
        xCounter += 16;
        runFrames.push_back(frame);
    }


    runAnimation = Animation(0.64f, {
        animFrame(0.48f, runFrames[3]),
        animFrame(0.32f, runFrames[2]),
        animFrame(0.16f, runFrames[1]),
        animFrame(0.0f, runFrames[0])});




}





// in the name
void Player::resetHealth()
{
    maxHealth = 100;
    playerHealth = maxHealth;
}


/**
 * @brief checks if player can dash
 * 
 */
void Player::dashUpdate(float& dt)
{
    dashTimer += dt;

    if(dashTimer >= dashWait)
    {
        allowDash = true;

        // playerShape.setFillColor(sf::Color::Red);
        
    }
    else
    {
        allowDash = false;
    }


}

/**
 * @brief shunts the player in their current direction, allowing them to dodge
 * 
 */
void Player::dash()
{

    if(allowDash == true)
    {
        allowDash = false;
        // playerShape.setFillColor(sf::Color::Green); just for testing
        dashTimer = 0.0f;
        sf::Vector2f delta = {getVel().x * 1.0f, getVel().y * 1.0f};
        setVel({getVel() + delta});
    }

}

void Player::increaseMaxHealth(float amount)
{
    maxHealth += amount;
    playerHealth += amount;
}