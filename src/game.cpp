/**
 * @file game.cpp
 * @author The Cool Guys
 * @brief 
 * @version 0.1
 * @date 2026-10-29
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include <SFML/Graphics.hpp>
#include "../include/game.h"
#include "../include/player.h"
#include "../include/enemyTemplates.h"
#include "../include/twister.h"
#include "upgradeScreen.h"

#include <algorithm>
#include <cstddef>


// ------------------------ ------------------------ ------------------------ ------------------------
// ------------------------ ------------------------ ------------------------ ------------------------

Game::Game()
{

    //Setup cursor
    // Hide the default OS cursor
    window.setMouseCursorVisible(true);
    // crosshair.png is 17x17, so 8.5 is its center
    cursorSprite.setOrigin({8.5f, 8.5f});
    cursorSprite.setScale({4.f, 4.f});

    window.setPosition({50, 50});
    window.setFramerateLimit(120);


    pixelFont.setSmooth(false);
    round_text.setFillColor(sf::Color(230, 226, 211));
    round_text.setPosition({0.f, 100.f});
    text_vel.setPosition({0, 200});

    menu = new MenuScreen(window);
    gameover = new MenuScreen(window);



    seed_random();


    loadAssets();
    
    //TEST DIALOGUE BOX
    dialogueBox.start({"You might be wondering what I'm doing here.", "AI took all of our jobs.", "Then they poisoned us with a virus and built mega robot spider freaks to kill us.", "We have to fight back."});


    // enemies.emplace_back(sf::Vector2f(500.0f, 500.0f), context);
    // enemies.back().setData(EnemyTypes::drone);
}

// ------------------------ ------------------------ ------------------------ ------------------------
// ------------------------ ------------------------ ------------------------ ------------------------

void Game::loadAssets() 
{
    // zombie animation

    // load frames into the zombie run animation
    zombieRun = Animation(0.64f, {
        animFrame(0.48f, *(assets.requestTexture("spritesheets/zombie_run/zombie_run2.png"))), // two is loaded twice as it is needed twice
        animFrame(0.32f, *(assets.requestTexture("spritesheets/zombie_run/zombie_run3.png"))),
        animFrame(0.16f, *(assets.requestTexture("spritesheets/zombie_run/zombie_run2.png"))),
        animFrame(0.0f, *(assets.requestTexture("spritesheets/zombie_run/zombie_run1.png")))
    });


    gameover->setBackgroundTexture(*(assets.requestTexture("menu/GameOver.png")));
    





}


// ------------------------ ------------------------ ------------------------ ------------------------
// ------------------------ ------------------------ ------------------------ ------------------------


void Game::MenuRun(MenuScreen& menu, bool on)
{
   
    
    
    while(on == true && menu.getPlayState() != Button::state::clicked)
    {
        sf::Vector2f mouseWorld = window.mouse_pos;

        if(menu.getQuitState() == Button::state::clicked)
        {
            menuOn = false;
            exit(1);
        }
        menu.updateScreen(mouseWorld);
        window.clear(sf::Color::Black);
        menu.render(window);
        // THEN DISPLAY
        window.display();
        // any time you have a draw loop inside a function you need the event loop or apparently windows will crash the game.
        window.handleInput(); 
        




    }
    
    
    on = false;
    
    
 

}

// ------------------------ ------------------------ ------------------------ ------------------------
// ------------------------ ------------------------ ------------------------ ------------------------

void Game::handleInput() {
    
    
    window.handleInput();

    MenuRun(*menu, menuOn);

    if(dialogueBox.isActive()) {
        if(window.spacePressed() == true) {
            dialogueBox.advance();
        }
        return;
    }
    if(upgradeScreen.isActive()) {
        return;
    }

    // Handle input on player
    player.handleInput(window.mouse_pos, dt);
}

// ------------------------ ------------------------ ------------------------


//W helper function
bool Game::running() const 
{
    return window.isOpen();
}


// ------------------------ ------------------------ ------------------------ ------------------------
// ------------------------ ------------------------ ------------------------ ------------------------

void Game::update() {
    // Get time between frames
    dt = clock.restart().asSeconds();

    window.setMouseCursorVisible(false);

    if(dialogueBox.isActive()) {
        dialogueBox.update(dt);
        return;
    }
    if(upgradeScreen.isActive()) {
    upgradeScreen.update(dt);
    // only runs on the frame a card gets picked
    if (!upgradeScreen.isActive()) {
        applyUpgrade(upgradeScreen.getPicked());
    }
    return;
}
    playerDeath();

    zombieRun.update(dt);

    // Update objects
    player.update(dt);

    handleCollisions();

    world.setOrigin(player.getPos());

    world.update(player);

    updateEnemies();
    bool isIntermission = roundManager.isIntermission();
    const int spawnCount = roundManager.update(static_cast<int>(enemies.size()));
    if (!isIntermission && roundManager.isIntermission()) {
        player.weapon.firing = false;
        player.heal(player.getPlayerHealth() * 0.20f);
        //IF ROUND NUMBER IS 1 GREATER THAN WEAPON TYPE NUMBER THEN THE NEXT WEAPON CARD HAS CHANCE TO SHOW
        upgradeScreen.start(roundManager.getRoundNumber() > (player.weapon.getType()));
        //upgradeScreen.start(player.weapon.getType() != 4);
    }
    if (spawnCount > 0)
    {

        const Chunk& c = world.access_chunk_at(
            int(player.getPos().x / Constants::CHUNK_SIZE) + randint(-2, 2),
            int(player.getPos().y / Constants::CHUNK_SIZE) + randint(-2, 2)
        );

        spawnEnemies(spawnCount, c.get_ul_corner(), {Constants::CHUNK_SIZE, Constants::CHUNK_SIZE});
    }

    hud.update(player.getPlayerHealth(), player.getMaxHealth(), player.weapon.getAmmo(), player.weapon.data.magazine_size);
    updateTestUI();

    cleanup();
}

// ------------------------ ------------------------ ------------------------

/**
 * @brief Spawns a number of enemies equal to quantity. Each enemy will spawn at a random position between bound_a and bound_b.
 * 
 * @param quantity # of enemies to spawn
 * @param bound_a Top left corner of the area enemies can spawn in
 * @param bound_b Bottom left corner of the area enemies can spawn in
 */
void Game::spawnEnemies(int quantity, const sf::Vector2f& bound_a, const sf::Vector2f& bound_b)
{
    sf::Vector2f delta = bound_b - bound_a;

    for (int i {}; i < quantity; i++)
    {

        //if (enemies.size() > 0) return; // Debug code for testing 1 enemy at a time

        // randomizes enemy position through rand
        enemies.emplace_back(
            sf::Vector2f(
                bound_a.x + delta.x * randomf(),
                bound_a.y + delta.y * randomf()
            ),
            context
        );

        float enemyKey = randomf();

        if (enemyKey > .5f)
        {
            if (enemyKey > .75f)
            {
                enemies.back().setData(EnemyTypes::sprinter);
            }
            else 
            {
                if (enemyKey > .55f)
                {
                    enemies.back().setData(EnemyTypes::injured);
                }
                else
                {
                    if (roundManager.getRoundNumber() > 5 && !context.boss_spawned)
                    {
                        enemies.back().setData(EnemyTypes::drone);
                        context.boss_spawned = true;
                    }
                    else
                    {
                        enemies.back().setData(EnemyTypes::strong);
                    }
                    
                }
            }
        }

        enemies.back().scaleForRound(roundManager.getRoundNumber());
            
    }

}



// ------------------------ ------------------------ ------------------------

// Update related functions
void Game::updateEnemies()
{
    for (Enemy& e : enemies)
    {
        e.update(dt, player);
        e.getShape().setTexture(&zombieRun.getTexture());

        tick_bullets(e.weapon.getBullets());
        tick_bullets(e.weapon2.getBullets());
    }

    tick_bullets(player.weapon.getBullets());

    //Loops through list and removes enemy if isDead returns true
    enemies.remove_if([](const Enemy& e) { return e.isDead(); });
}


void Game::tick_bullets(std::list<Bullet>& bullets)
{
    for (Bullet& bullet : bullets)
    {
        bullet.update(dt);

        bool hit = false;

        for (Enemy& e : enemies)
        {
            if (bullet.colliding(e.getPos(), e.getShape().getRadius()))
            {
                e.damage(bullet.damage);
                e.getShape().setFillColor(sf::Color::Red);
                context.assets.playSound(sfx_bullet_hit);

                hit = true;
                break;
            }
        }

        if (bullet.colliding(player.getPos() + player.getVel() * .1f, player.playerShape.getRadius()))
        {
            player.damage(bullet.damage);
            hit = true;
        }

        // const sf::Vector2f position = bullet.getPosition();
        // const float margin = bullet.getRadius();

        const bool offscreen =
            (bullet.getPos() - context.window.world_reference - context.window.screen_center).lengthSquared() > 100000000.f;
            // position.x + margin < 0.f || position.x - margin > Constants::WINDOW_WIDTH ||
            // position.y + margin < 0.f || position.y - margin > Constants::WINDOW_HEIGHT;

        if (hit || offscreen)
        {
            bullet.remove = true;
        }
    }

    bullets.remove_if([](const Bullet& b){ return b.remove; });
}

// ------------------------ ------------------------ ------------------------

// ------------------------ ------------------------ ------------------------

// Update the ui that draws on the screen for testing purposes. This should be replaced with a real ui drawing function at some point.
void Game::updateTestUI()
{
    if (roundManager.isIntermission())
    {
        round_text.setString(
            "Next round: " + std::to_string(roundManager.getRoundNumber() + 1) +
            " in " + std::to_string(roundManager.getIntermissionSecondsRemaining()) + "s"
        );
    }
    else
    {
        round_text.setString(
            "Round: " + std::to_string(roundManager.getRoundNumber()) +
            " | Alive: " + std::to_string(enemies.size()) +
            " | To spawn: " + std::to_string(roundManager.getRemainingToSpawn())
        );
    }

    std::string vel_str = "Vel: (" + std::to_string(player.getVel().x) + ", " + std::to_string(player.getVel().y) + ")";
    
    text_vel.setString(vel_str);
    
}

void Game::handleCollisions()
{
    for (Enemy& e : enemies)
    {
        e.collidePlayer(player);

        for (Enemy& other : enemies)
        {
            if (&e != &other)
            {
                e.collide(other);
            }
        }
    }
}

// ------------------------ ------------------------ ------------------------ ------------------------
// ------------------------ ------------------------ ------------------------ ------------------------

void Game::render() {
    window.clear(sf::Color::Black);

    window.update(player.getPos());
    
    //DONT DELETE THESE LINES
    //sf::Vector2i pixelPos = window.mouse_pos;
    //sf::Vector2f worldPos = window.mapPixelToCoords(pixelPos);
    cursorSprite.setPosition(window.mouse_pos);

    window.prepareDraw();

    // First draw the world background
    world.renderChunks(window);
    world.renderObjects(window);

    // THEN DRAW
    window.draw(round_text);
    window.draw(text_vel);
    player.render(window);
    
    drawBullets();

    drawEnemies();

    //If no dialogue active, then draw HUD
    if (!dialogueBox.isActive()) {
        hud.render(window);
    }
    upgradeScreen.render(window);
    window.draw(cursorSprite);

    dialogueBox.render(window);

    // THEN DISPLAY
    window.display();
}

// ------------------------ ------------------------ ------------------------

void Game::drawEnemies()
{
    for (Enemy& e : enemies)
    {
        e.render(window);
    }
}

void Game::drawBullets()
{
    for (Bullet& bullet : player.weapon.getBullets())
    {
        bullet.render(window);
    }

    for (Enemy& e : enemies)
    {
        for (Bullet& bullet : e.weapon.getBullets())
        {
            bullet.render(window);
        }
        for (Bullet& bullet : e.weapon2.getBullets())
        {
            bullet.render(window);
        }
    }
}

void Game::cleanup()
{

    world.cleanup();

}






void Game::playerDeath()
{
    if(player.getPlayerHealth() <=0)
    {
        gameOver = true;
        assets.playSound("cinematic-boom.mp3");
        window.setMouseCursorVisible(true);
        MenuRun(*gameover, gameOver);
        if(gameover->getPlayState() == Button::state::clicked)
        {
            gameover->changePlayButton().setState(Button::state::idle);
            reset();
            
        }

    }


}




/**
 * @brief resets all pertinent aspects of the game
 * 
 */
void Game::reset()
{
    // reset player health
    player.resetHealth();
    
    // refill magazine
    player.weapon.setType(2);
    
    // empty out enemies
    enemies.clear();


    roundManager.reset();


    
}

void Game::applyUpgrade(UpgradeType type)
{
    WeaponData& gun = player.weapon.data;

    switch (type) {
        case UpgradeType::Damage:
            gun.damage *= 1.25f;
            break;
        case UpgradeType::FireRate:
            gun.cooldown *= 0.8f;
            if (gun.burst_size > 1) {
                gun.burst_size += 1;
            }
            break;
        case UpgradeType::Health:
            player.increaseMaxHealth(25);
            break;
        case UpgradeType::Magazine:
            gun.magazine_size += std::max(1, gun.magazine_size / 2);
            gun.reload_amount = gun.magazine_size;
            player.weapon.fillAmmo();
            break;
        case UpgradeType::Reload:
            gun.reload_time *= 0.8f;
            break;
        case UpgradeType::NewGun:
            player.weapon.setType(player.weapon.getType() + 1);
            break;
    }
    player.weapon.refreshTimers();
}