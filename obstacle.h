#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <SFML/Graphics.hpp>
#include <string>

class Obstacle {
private:
    sf::Sprite sprite;
    sf::Texture texture; 
    float speed;

public:
    Obstacle(float startX, float startY, std::string texturePath);
    void update(float dt);
    void draw(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;
    float getPositionX() const;
    float getPositionY() const { return sprite.getPosition().y; }
};

#endif