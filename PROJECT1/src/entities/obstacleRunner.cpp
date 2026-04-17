#include "ObstacleRunner.hpp"

ObstacleRunner::ObstacleRunner(sf::Texture& texture, ObstacleType type,
                                float x, float y)
    : sprite(texture), // texture passée directement au constructeur du sprite
      type(type)
{
    // 1. Ajuster l'échelle selon le type
    if (type == ObstacleType::Ground) {
        sprite.setScale({0.2f, 0.3f}); // Large et haut
    } else {
        sprite.setScale({0.15f, 0.15f});
    }

    // 2. Positionner (en ajustant y pour que le bas touche le sol si besoin)
    sprite.setPosition({x, y});
}

void ObstacleRunner::update(float dt) {
    // déplace vers la gauche
    sprite.move({-speed * dt, 0.f});
}

void ObstacleRunner::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

bool ObstacleRunner::isOffScreen() const {
    return sprite.getPosition().x + sprite.getGlobalBounds().size.x < 0.f;
}

sf::FloatRect ObstacleRunner::getBounds() const {
    return sprite.getGlobalBounds();
}

ObstacleType ObstacleRunner::getType() const { return type; }