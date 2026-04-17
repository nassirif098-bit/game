#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "../utils/SoundManager.hpp"

enum class PlayerState {
    Alive,
    Hurt,
    Dead
};

class Obstacle;

class Obstacle;

class Player {
public:
    Player(sf::Texture& run1, sf::Texture& run2, SoundManager& sounds);

    void handleInput(float dt, const std::vector<Obstacle>& obstacles);
    void draw(sf::RenderWindow& window);
    void reset();
    void takeHit();

    sf::Vector2f  getPosition() const;
    sf::FloatRect getBounds()   const;
    int           getLives()    const;
    PlayerState   getState()    const;

private:
    sf::Sprite sprite;
    sf::Texture& run1Tex;
    sf::Texture& run2Tex;
    SoundManager& sounds;

    // animation
    float animTimer = 0.f;
    float animSpeed = 0.15f;
    int   currentFrame = 0;
    bool  isMoving = false;

    // hurt state
    PlayerState state = PlayerState::Alive;
    float hurtTimer = 0.f;
    float hurtDuration = 2.f;
    float blinkTimer = 0.f;
    bool visible = true;

    // lives
    int lives = 3;

    // movement
    float speed = 200.f;
    float gravity = 800.f;
    float jumpForce = -450.f;
    float verticalSpeed = 0.f;
    bool  isOnGround = false;
    int   jumpsLeft = 0;
    int   maxJumps = 2;
    bool  jumpPressed = false;
};
