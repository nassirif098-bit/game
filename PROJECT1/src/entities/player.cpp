#include "Player.hpp"
#include "Obstacle.hpp"
#include "../utils/Math.hpp"
#include <SFML/Window/Keyboard.hpp>

Player::Player(sf::Texture& run1, sf::Texture& run2, SoundManager& sounds)
    : sprite(run1),
      run1Tex(run1),
      run2Tex(run2),
      sounds(sounds)
{
    sprite.setPosition({100.f, 400.f});
    sprite.setScale({0.5f, 0.5f});
}

void Player::handleInput(float dt, const std::vector<Obstacle>& obstacles) {

    // --------------------------------------------------------
    // EFFET BLESSURE — clignotement
    // --------------------------------------------------------
    if (state == PlayerState::Hurt) {
        hurtTimer  += dt;
        blinkTimer += dt;

        // clignote toutes les 0.1 secondes
        if (blinkTimer >= 0.1f) {
            blinkTimer = 0.f;
            visible    = !visible;
        }

        // fin du clignotement après hurtDuration secondes
        if (hurtTimer >= hurtDuration) {
            hurtTimer  = 0.f;
            blinkTimer = 0.f;
            visible    = true;
            state      = PlayerState::Alive;
        }
    }

    // --------------------------------------------------------
    // 1. GRAVITÉ
    // --------------------------------------------------------
    verticalSpeed += gravity * dt;
    sprite.move({0.f, verticalSpeed * dt});

    isOnGround = false;
    for (const auto& obs : obstacles) {
        if (sprite.getGlobalBounds().findIntersection(obs.getBounds())) {
            sprite.setPosition({
                sprite.getPosition().x,
                obs.getBounds().position.y - sprite.getGlobalBounds().size.y
            });
            verticalSpeed = 0.f;
            isOnGround    = true;
        }
    }

    // --------------------------------------------------------
    // 2. SAUT
    // --------------------------------------------------------
    if (isOnGround) jumpsLeft = maxJumps;

    bool jumpKey = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up);
    if (jumpKey && !jumpPressed && jumpsLeft > 0) {
        verticalSpeed = jumpForce;
        jumpsLeft--;
        isOnGround = false;
    }
    jumpPressed = jumpKey;

    // --------------------------------------------------------
    // 3. MOUVEMENT HORIZONTAL
    // --------------------------------------------------------
    float moveX = 0.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) moveX += 0.01f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))  moveX -= 0.01f;

    isMoving = (moveX != 0.f);

    if (moveX != 0.f) {
        sprite.move({moveX * speed * dt, 0.f});

        // flip du sprite selon la direction
        if (moveX < 0.f) sprite.setScale({-0.5f, 0.5f});
        else             sprite.setScale({0.5f,  0.5f});

        for (const auto& obs : obstacles) {
            if (sprite.getGlobalBounds().findIntersection(obs.getBounds())) {
                sprite.move({-moveX * speed * dt, 0.f});
                break;
            }
        }
    }

    // --------------------------------------------------------
    // 4. ANIMATION + SON DE COURSE
    // --------------------------------------------------------
    if (isMoving) {
        sounds.playRun(); // son de course

        animTimer += dt;
        if (animTimer >= animSpeed) {
            animTimer    = 0.f;
            currentFrame = (currentFrame + 1) % 2;
            if (currentFrame == 0) sprite.setTexture(run1Tex);
            else                   sprite.setTexture(run2Tex);
        }
    } else {
        sounds.stopRun(); // arrête le son
        sprite.setTexture(run1Tex);
        currentFrame = 0;
        animTimer    = 0.f;
    }
}

void Player::takeHit() {
    // invincibilité temporaire si déjà blessé
    if (state == PlayerState::Hurt) return;

    lives--;
    sounds.playHurt(); // son de blessure

    if (lives <= 0)
        state = PlayerState::Dead;
    else {
        state     = PlayerState::Hurt;
        hurtTimer = 0.f;
    }
}

void Player::draw(sf::RenderWindow& window) {
    if (visible) window.draw(sprite); // clignotement si blessé
}

void Player::reset() {
    sprite.setPosition({100.f, 400.f});
    sprite.setTexture(run1Tex);
    sprite.setScale({0.5f, 0.5f});
    verticalSpeed = 0.f;
    isOnGround    = false;
    jumpsLeft     = 0;
    jumpPressed   = false;
    currentFrame  = 0;
    animTimer     = 0.f;
    lives         = 3;
    state         = PlayerState::Alive;
    hurtTimer     = 0.f;
    blinkTimer    = 0.f;
    visible       = true;
    sounds.stopRun();
}

sf::Vector2f  Player::getPosition() const { return sprite.getPosition(); }
sf::FloatRect Player::getBounds()   const { return sprite.getGlobalBounds(); }
PlayerState   Player::getState()    const { return state; }
int           Player::getLives()    const { return lives; }