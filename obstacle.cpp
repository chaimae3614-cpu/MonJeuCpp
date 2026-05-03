#include "obstacle.h"

Obstacle::Obstacle(float startX, float startY, std::string texturePath) {
    if (texture.loadFromFile(texturePath)) {
        sprite.setTexture(texture);
        sprite.setScale(0.28f, 0.28f);
    }
    sprite.setPosition(startX, startY);
    speed = 450.0f;
}

void Obstacle::update(float dt) {
    sprite.move(-speed * dt, 0);
}

void Obstacle::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

sf::FloatRect Obstacle::getBounds() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();
    return sf::FloatRect(bounds.left + 15, bounds.top + 10, bounds.width - 30, bounds.height - 15);
}

float Obstacle::getPositionX() const {
    return sprite.getPosition().x;
}