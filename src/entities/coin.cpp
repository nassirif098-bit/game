#include "Coin.hpp"
#include <cmath> // For std::sin

// ============================================================
//  Coin constructor
// ============================================================
Coin::Coin(const sf::Texture& texture, sf::Vector2f position)
    : m_sprite(texture),
      m_baseY(position.y) // Store base Y for floating animation
{
    // Center the origin so scaling rotates from the center
    m_sprite.setOrigin({texture.getSize().x / 2.f, texture.getSize().y / 2.f});
    
    // Set initial position
    m_sprite.setPosition({position.x, m_baseY});
    
    // Scale the coin to fit the game resolution
    m_sprite.setScale({0.2f, 0.2f});
}

// ============================================================
//  Update coin - handles scrolling, floating, and collection animation
// ============================================================
void Coin::update(float dt, float scrollSpeed) {
    // --- CASE 1: COIN HAS BEEN COLLECTED ---
    if (m_collected) {
        m_collectTimer += dt;
        
        // Visual effect: Coin grows bigger
        float scale = 0.2f + m_collectTimer * 2.f;
        m_sprite.setScale({scale, scale});
        
        // Visual effect: Coin fades out (alpha decreases)
        int alpha = static_cast<int>(255 * (1.f - m_collectTimer / m_collectDuration));
        if (alpha < 0) alpha = 0;
        m_sprite.setColor({255, 255, 255, static_cast<uint8_t>(alpha)});
        
        return; // Stop updating if collected
    }

    // --- CASE 2: COIN IS ACTIVE ---

    // 1. Horizontal movement: scroll left with the background
    // This gives the feeling that the coin is placed in the level
    m_sprite.move({-scrollSpeed * dt, 0.f});

    // 2. Vertical floating: Use sine wave for bobbing animation
    m_floatTimer += dt;
    float currentX = m_sprite.getPosition().x;
    
    // Calculate new Y position: BaseY + (Sine * Amplitude)
    float newY = m_baseY + std::sin(m_floatTimer * m_floatSpeed) * m_floatAmpl;
    m_sprite.setPosition({currentX, newY});
}

// ============================================================
//  Draw the coin
// ============================================================
void Coin::draw(sf::RenderWindow& window) const {
    // Only draw if not completely collected
    if (!m_collected || m_collectTimer < m_collectDuration) {
        window.draw(m_sprite);
    }
}

// ============================================================
//  Get collision bounds
// ============================================================
sf::FloatRect Coin::getBounds() const { 
    return m_sprite.getGlobalBounds(); 
}

// ============================================================
//  Check if coin is off screen (past left edge)
// ============================================================
bool Coin::isOffScreen() const {
    return m_sprite.getPosition().x + m_sprite.getGlobalBounds().size.x < 0.f;
}

// ============================================================
//  Check if coin is collected
// ============================================================
bool Coin::isCollected() const {
    return m_collected;
}

// ============================================================
//  Collect the coin
// ============================================================
void Coin::collect() {
    if (!m_collected) {
        m_collected = true;
        m_collectTimer = 0.f; // Start collection animation
    }
}