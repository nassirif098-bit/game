#include "Bullet.hpp"

Bullet::Bullet() {
    shape.setSize({10.f, 5.f});
    shape.setFillColor(sf::Color::Yellow);
}

void Bullet::shoot(sf::Vector2f from, sf::Vector2f dir) {
    shape.setPosition(from);
    direction = dir;
    active    = true;
}

void Bullet::update() {
    if (!active) return;
    shape.move(direction * speed * (1.f / 60.f));
    auto pos = shape.getPosition();
    if (pos.x > 800.f || pos.x < 0.f ||
        pos.y > 600.f || pos.y < 0.f)
        active = false;
}

void Bullet::draw(sf::RenderWindow& window) {
    if (active) window.draw(shape);
}

bool          Bullet::isActive()  const { return active; }
sf::FloatRect Bullet::getBounds() const { return shape.getGlobalBounds(); }
void          Bullet::deactivate()      { active = false; }