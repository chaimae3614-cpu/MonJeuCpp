#ifndef ENTITY_H
#define ENTITY_H
#include <SFML/Graphics.hpp>

class Entity {
protected:
    sf::Sprite sprite;
    sf::Texture texture;
public:
    virtual ~Entity() {}
    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window) { window.draw(sprite); }
    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
};
#endif