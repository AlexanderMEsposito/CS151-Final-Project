#include "../include/renderer.h"
#include "../include/constants.h"
#include "../include/twister.h"


Renderer::Renderer(): 
window(
    sf::VideoMode({
        static_cast<unsigned>(Constants::WINDOW_WIDTH), 
        static_cast<unsigned>(Constants::WINDOW_HEIGHT)
    }), 
    "Unfinished Zombie Game 2"
    )
{

    m_screen_center = {Constants::WINDOW_WIDTH / 2, Constants::WINDOW_HEIGHT / 2};
    window.setKeyRepeatEnabled(false);

}


void Renderer::handleInput()
{
    m_space_pressed = false;
    m_e_pressed = false;
    m_escape_pressed = false;
    // Process events
    while (const std::optional event = window.pollEvent())
    {
        // Close window: exit
        if (event->is<sf::Event::Closed>()) {
            window.close();
            exit(0);
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Space) {
                m_space_pressed = true;
            }
            if (key->code == sf::Keyboard::Key::E) {
                m_e_pressed = true;
            }
            if (key->code == sf::Keyboard::Key::Escape) {
                m_escape_pressed = true;
            }
        }
    }

    // Get mouse position this frame
    m_mouse_pos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
}

void Renderer::update(const sf::Vector2f& worldReference)
{
    m_world_reference = worldReference;

    // Screen shake decay
    screen_shake *= Constants::SCREEN_SHAKE_DECAY;
}

void Renderer::close()
{
    window.close();
}

void Renderer::setMouseCursorVisible(bool change) {
    window.setMouseCursorVisible(change);
}

sf::Vector2f Renderer::mapPixelToCoords(sf::Vector2i pixelPos) {
    return window.mapPixelToCoords(pixelPos);
}

// Transform
void Renderer::setPosition(const sf::Vector2i& pos)
{
    window.setPosition(pos);
}


void Renderer::setFramerateLimit(float fps)
{

    window.setFramerateLimit(fps);

}


// Effects
void Renderer::addScreenShake(float amount)
{

    if (amount > screen_shake)
    {
        screen_shake = amount;
    }

}

// Drawing

void Renderer::clear(const sf::Color& color)
{
    window.clear(color);
}

void Renderer::prepareDraw()
{

    // Reset render states
    states = sf::RenderStates::Default;

    draw_offset = {randrange(-screen_shake, screen_shake), randrange(-screen_shake, screen_shake)};

    states.transform.translate(draw_offset);
}

void Renderer::draw(const sf::Drawable& drawable)
{
    window.draw(drawable, states);
}

void Renderer::draw_verts(const sf::Vertex *vertices, std::size_t vertexCount, sf::PrimitiveType type)
{
    window.draw(vertices, vertexCount, type, states);
}

void Renderer::display()
{
    window.display();
}



/**
 * @brief gets the size of the window (alternative to sf::RenderWindow getSize() )
 * 
 * @return sf::Vector2u 
 */
unsigned int Renderer::getWindowSizeX()
{
    return window.getSize().x;
}



/**
 * @brief gets the size of the window (alternative to sf::RenderWindow getSize() )
 * 
 * @return sf::Vector2u 
 */
unsigned int Renderer::getWindowSizeY()
{
    return window.getSize().y;
}