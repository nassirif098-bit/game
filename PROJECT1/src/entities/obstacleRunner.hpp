#pragma once
#include <SFML/Graphics.hpp>

enum class ObstacleType {
    Ground,
    Air
};

class ObstacleRunner {
public:
    ObstacleRunner(sf::Texture& texture, ObstacleType type, float x, float y);

    void update(float dt);
    void draw(sf::RenderWindow& window);

    bool          isOffScreen() const;
    sf::FloatRect getBounds()   const;
    ObstacleType  getType()     const;

private:
    sf::Sprite    sprite;
    ObstacleType  type;
    float         speed = 300.f; // plus vite que bg
};