#include "Enemy.hpp"
#include "../utils/Math.hpp"
#include <cmath>

Enemy::Enemy(sf::Texture& texture) : sprite(texture) {
    sprite.setPosition({600.f, 300.f});
    sprite.setTextureRect(sf::IntRect({0, 2 * 64}, {64, 64}));
    sprite.setScale({1.5f, 1.5f});

    patrolPoints.push_back({500.f, 300.f});
    patrolPoints.push_back({650.f, 300.f});
}

void Enemy::update(float dt, sf::Vector2f playerPos) {
    sf::Vector2f diff     = playerPos - sprite.getPosition();
    float        distance = std::sqrt(diff.x * diff.x + diff.y * diff.y);

    if (distance < detectionRange)
        state = EnemyState::Chase;
    else
        state = EnemyState::Patrol;

    if (state == EnemyState::Patrol) patrol(dt);
    else                             chase(dt, playerPos);
}

void Enemy::patrol(float dt) {
    sf::Vector2f target   = patrolPoints[currentPoint];
    sf::Vector2f diff     = target - sprite.getPosition();
    float        distance = std::sqrt(diff.x * diff.x + diff.y * diff.y);

    if (distance < 5.f) {
        currentPoint = (currentPoint + 1) % patrolPoints.size();
        return;
    }
    sprite.move(normalizedVector(diff) * patrolSpeed * dt);
}

void Enemy::chase(float dt, sf::Vector2f playerPos) {
    sf::Vector2f diff = playerPos - sprite.getPosition();
    sprite.move(normalizedVector(diff) * chaseSpeed * dt);
}

void Enemy::draw(sf::RenderWindow& window) { window.draw(sprite); }

void Enemy::reset() {
    sprite.setPosition({600.f, 300.f});
    state        = EnemyState::Patrol;
    currentPoint = 0;
}

sf::Vector2f  Enemy::getPosition() const { return sprite.getPosition(); }
sf::FloatRect Enemy::getBounds()   const { return sprite.getGlobalBounds(); }