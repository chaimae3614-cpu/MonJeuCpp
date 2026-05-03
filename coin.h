#ifndef COIN_H
#define COIN_H
#include <SFML/Graphics.hpp>

class Coin {
private:
    sf::Sprite sprite;
    sf::Texture texture;
public:
    Coin(float x, float y, const sf::Texture& tex) {
        sprite.setTexture(tex);
        sprite.setScale(0.1f, 0.1f); 
        sprite.setPosition(x, y);
    }
    void update(float dt) { sprite.move(-450.f * dt, 0.f); }
    void draw(sf::RenderWindow& window) { window.draw(sprite); }
    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
    float getPositionX() { return sprite.getPosition().x; }
};
#endif
