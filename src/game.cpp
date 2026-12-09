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
#include "../include/weaponTemplates.h"

#include <cmath>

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

    menu = new MenuScreen(window);
    gameover = new MenuScreen(window);



    seed_random();


    loadAssets();
    world.setOrigin(player.getPos());
    //TEST DIALOGUE BOX
    dialogueBox.start({"You might be wondering what I'm doing here.", "AI took all of our jobs.", "Then they poisoned us with a virus and built mega robot spider freaks to kill us.", "We have to fight back."});

    tracker.setTexture(assets.requestTexture("hud/tracker.png"));
    tracker.setSize({50.f, 50.f});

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
    if (!upgradeScreen.isActive() && upgradeScreen.madePick()) {
        if (upgradeScreen.isShop()) {
            shopPrice += 4; // each thing you buy makes the next one cost more
        }
        applyUpgrade(upgradeScreen.getPicked());
    }
    return;
}
    playerDeath();

    zombieRun.update(dt);

    // Press E near the dropped vulcan or a merchant
    if (interactTarget != nullptr && window.ePressed()) {
        interact(*interactTarget);
        if (upgradeScreen.isActive()) return; // the shop opened
    }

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
        upgradeScreen.start(canGetNewGun(), magnetWeight());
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

    hud.update(player.getPlayerHealth(), player.getMaxHealth(), player.weapon.getAmmo(), player.weapon.data.magazine_size, player.money);
    //updateTestUI();
    update_tracker();

    cleanup();

    // Find what the player could press E on. Done after cleanup so the pointer stays valid until next frame
    interactTarget = world.findInteractable(player.getPos() + player.getVel() * 0.1f + window.screen_center);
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

        // Drone rounds (3, 6, 9...): the first zombie of the round's first wave is the drone instead
        bool makeDrone = roundManager.isDroneRound() && droneRound != roundManager.getRoundNumber() && !context.boss_spawned;

        // randomizes enemy position through rand
        enemies.emplace_back(
            sf::Vector2f(
                bound_a.x + delta.x * randomf(),
                bound_a.y + delta.y * randomf()
            ),
            context
        );

        float enemyKey = randomf();

        if (makeDrone)
        {
            enemies.back().setData(EnemyTypes::drone);
            context.boss_spawned = true;
            droneRound = roundManager.getRoundNumber();
        }
        else if (enemyKey > .5f)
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
                    enemies.back().setData(EnemyTypes::strong);
                    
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
                // Piercing bullets skip enemies they already went through
                if (std::find(bullet.alreadyHit.begin(), bullet.alreadyHit.end(), &e) != bullet.alreadyHit.end())
                {
                    continue;
                }

                e.damage(bullet.damage);
                e.getShape().setFillColor(sf::Color::Red);
                context.assets.playSound(sfx_bullet_hit);

                if (bullet.pierce > 0)
                {
                    // Blow through this enemy and keep going
                    bullet.pierce--;
                    bullet.alreadyHit.push_back(&e);
                    continue;
                }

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


void Game::update_tracker()
{
    if (enemies.empty()) return;
    
    enemy_centroid = {0.f, 0.f};

    for (Enemy& e : enemies)
    {
        enemy_centroid += e.getPos();
    }

    enemy_centroid /= float(enemies.size());

    sf::Vector2f tpos = enemy_centroid - window.world_reference + window.screen_center;

    show_tracker = false;

    if (tpos.x > 2 * window.screen_center.x - 100.f)
    {
        tpos.x = 2 * window.screen_center.x - 100.f;
        show_tracker = true;
    }

    if (tpos.x < 50.f)
    {
        tpos.x = 50.f;
        show_tracker = true;
    }

    if (tpos.y > 2 * window.screen_center.y - 100.f)
    {
        tpos.y = 2 * window.screen_center.y - 100.f;
        show_tracker = true;
    }

    if (tpos.y < 50.f)
    {
        tpos.y = 50.f;
        show_tracker = true;
    }

    tracker.setPosition(tpos);

}

// ------------------------ ------------------------ ------------------------

// ------------------------ ------------------------ ------------------------

// Update the ui that draws on the screen for testing purposes. This should be replaced with a real ui drawing function at some point.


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
    player.render(window);
    
    drawBullets();

    drawEnemies();

    // "E" pop-up over the vulcan / merchant
    if (!dialogueBox.isActive() && !upgradeScreen.isActive()) {
        drawInteractPrompt();
    }

    //If no dialogue active, then draw HUD
    if (!dialogueBox.isActive()) {
        hud.render(window);
    }
    upgradeScreen.render(window);
    window.draw(cursorSprite);

    dialogueBox.render(window);
    drawTracker();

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
    player.weapon.setType(0);

    // lose the magnet upgrades and reset the shop
    player.magnetRange = Player::BASE_MAGNET;
    player.money = 0;
    shopPrice = 8;
    interactTarget = nullptr;
    droneRound = 0;
    context.boss_spawned = false;
    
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
            player.weapon.setType(std::min(player.weapon.getType() + 1, WeaponTemplates::LAST_PLAYER_GUN));
            break;
        case UpgradeType::Magnet:
            player.magnetRange += 200.f;
            break;
    }
    player.weapon.refreshTimers();
}


/**
 * @brief Do whatever the object is for: pick up the vulcan, or open the merchant's shop
 */
void Game::interact(Object& target)
{
    if (target.data.interact == 1)
    {
        // Counts as having the best gun, so the New Gun card stops showing up
        player.weapon.setType(WeaponTemplates::LAST_PLAYER_GUN);
        target.remove();
    }
    else if (target.data.interact == 2)
    {
        player.weapon.firing = false;
        upgradeScreen.startShop(player.money, shopPrice, canGetNewGun(), magnetWeight());
    }
    interactTarget = nullptr;
}

/**
 * @brief Little floating pop-up with an E key over whatever the player can interact with
 */
void Game::drawInteractPrompt()
{
    if (interactTarget == nullptr) return;

    const sf::Color dark(34, 32, 52);
    const sf::Color navy(24, 23, 38, 230);
    const sf::Color steel(107, 117, 115);
    const sf::Color cream(230, 226, 211);

    // Float above the object and bob up and down a little
    static sf::Clock bobClock;
    float bob = std::round(std::sin(bobClock.getElapsedTime().asSeconds() * 4.f) * 4.f);
    sf::Vector2f anchor = interactTarget->getPos() - window.world_reference;
    anchor.y -= interactTarget->data.size.y / 2.f + 40.f + bob;

    sf::Text label(pixelFont, interactTarget->data.interact == 1 ? "Pick up" : "Shop", 30);
    label.setFillColor(cream);

    const float key = 44.f, pad = 12.f, gap = 14.f;
    float width = pad + key + gap + label.getLocalBounds().size.x + pad + 4.f;
    float height = key + pad * 2.f - 8.f;
    sf::Vector2f topLeft(std::round(anchor.x - width / 2.f), std::round(anchor.y - height));

    // Panel with a drop shadow and a little pointer underneath
    sf::RectangleShape shadow({width, height});
    shadow.setPosition(topLeft + sf::Vector2f(5.f, 5.f));
    shadow.setFillColor(sf::Color(0, 0, 0, 110));
    window.draw(shadow);

    sf::ConvexShape pointer(3);
    pointer.setPoint(0, {anchor.x - 10.f, topLeft.y + height - 1.f});
    pointer.setPoint(1, {anchor.x + 10.f, topLeft.y + height - 1.f});
    pointer.setPoint(2, {anchor.x, topLeft.y + height + 11.f});
    pointer.setFillColor(steel);
    window.draw(pointer);

    sf::RectangleShape panel({width, height});
    panel.setPosition(topLeft);
    panel.setFillColor(navy);
    panel.setOutlineColor(steel);
    panel.setOutlineThickness(3.f);
    window.draw(panel);

    // Keycap: light top, darker bottom edge so it looks pressable
    sf::Vector2f keyPos = topLeft + sf::Vector2f(pad, (height - key) / 2.f - 2.f);
    sf::RectangleShape keyBase({key, key});
    keyBase.setPosition(keyPos + sf::Vector2f(0.f, 4.f));
    keyBase.setFillColor(sf::Color(150, 144, 130));
    keyBase.setOutlineColor(dark);
    keyBase.setOutlineThickness(3.f);
    window.draw(keyBase);

    sf::RectangleShape keyTop({key, key - 4.f});
    keyTop.setPosition(keyPos);
    keyTop.setFillColor(cream);
    keyTop.setOutlineColor(dark);
    keyTop.setOutlineThickness(3.f);
    window.draw(keyTop);

    sf::Text letter(pixelFont, "E", 30);
    letter.setFillColor(dark);
    sf::FloatRect lb = letter.getLocalBounds();
    letter.setOrigin({std::round(lb.position.x + lb.size.x / 2.f), std::round(lb.position.y + lb.size.y / 2.f)});
    letter.setPosition({std::round(keyPos.x + key / 2.f), std::round(keyPos.y + (key - 4.f) / 2.f)});
    window.draw(letter);

    sf::FloatRect tb = label.getLocalBounds();
    label.setOrigin({0.f, std::round(tb.position.y + tb.size.y / 2.f)});
    label.setPosition({std::round(keyPos.x + key + gap), std::round(topLeft.y + height / 2.f)});
    window.draw(label);
}


/**
 * @brief New Gun card can show once the round number passes the gun number, and never past the vulcan
 */
bool Game::canGetNewGun()
{
    return player.weapon.getType() < WeaponTemplates::LAST_PLAYER_GUN && roundManager.getRoundNumber() > player.weapon.getType();
}


/**
 * @brief How likely the Magnet card is compared to the others, until you have one:
 * 3x in rounds 1-3, 2x after that. Normal once you have it
 */
int Game::magnetWeight()
{
    if (player.magnetRange > 0) return 1;
    return (roundManager.getRoundNumber() <= 3) ? 3 : 2;
}



void Game::drawTracker()
{

    if (!show_tracker) return;

    window.draw(tracker);

}
