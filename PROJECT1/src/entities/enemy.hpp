#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

enum class EnemyState { Patrol, Chase };

class Enemy {
public:
    Enemy(sf::Texture& texture);

    void update(float dt, sf::Vector2f playerPos);
    void draw(sf::RenderWindow& window);
    void reset();

    sf::Vector2f  getPosition() const;
    sf::FloatRect getBounds()   const;
    void kill();
    bool isAlive() const;

    private:
    sf::Sprite  sprite;
    EnemyState  state = EnemyState::Patrol;

    std::vector<sf::Vector2f> patrolPoints;
    int   currentPoint   = 0;
    float patrolSpeed    = 80.f;
    float chaseSpeed     = 150.f;
    float detectionRange = 250.f;

    void patrol(float dt);
    void chase(float dt, sf::Vector2f playerPos);
};