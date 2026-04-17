#pragma once
#include <SFML/Graphics.hpp>

class Bullet {
public:
    Bullet();

    void shoot(sf::Vector2f from, sf::Vector2f direction);
    void update();
    void draw(sf::RenderWindow& window);

    bool          isActive()  const;
    sf::FloatRect getBounds() const;
    void          deactivate();

private:
    sf::RectangleShape shape;
    sf::Vector2f       direction;
    float              speed  = 400.f;
    bool               active = false;
};