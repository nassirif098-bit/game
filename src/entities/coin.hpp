#pragma once
#include <SFML/Graphics.hpp>

// ============================================================
//  Coin - collectable item that gives points
//  Coins float up and down and spin when collected
// ============================================================
class Coin {
public:
    // Constructor - creates a coin at the specified position
    Coin(const sf::Texture& texture, sf::Vector2f position);
    
    // Update coin animation and scrolling
    void update(float dt, float scrollSpeed);
    
    // Draw the coin on screen
    void draw(sf::RenderWindow& window) const;
    
    // Get the collision bounds of the coin
    sf::FloatRect getBounds() const;
    
    // Get the current position of the coin
    sf::Vector2f getPosition() const { return m_sprite.getPosition(); }
    
    // Check if coin is off the left side of the screen
    bool isOffScreen() const;
    
    // Check if coin has been collected
    bool isCollected() const;
    
    // Check if coin is ready to be removed from memory
    bool isReadyForRemoval() const { return m_collected && m_collectTimer >= m_collectDuration; }
    
    // Collect the coin (called when player touches it)
    void collect();
    
    // Get animation progress (0 to 1) for visual effects
    float getCollectProgress() const { return m_collected ? m_collectTimer / m_collectDuration : 0.f; }

private:
    sf::Sprite m_sprite;        // The visual representation of the coin
    float      m_baseY        = 0.f;      // Base Y position for floating animation
    bool       m_collected    = false;    // Whether the coin has been collected
    float      m_collectTimer    = 0.f;   // Timer for collection animation
    float      m_collectDuration = 0.2f;  // How long collection animation lasts
    float      m_floatTimer = 0.f;        // Timer for floating animation
    float      m_floatSpeed = 4.0f;       // Speed of floating animation
    float      m_floatAmpl  = 8.0f;       // Amplitude of floating animation
};