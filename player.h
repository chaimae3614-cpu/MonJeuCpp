#ifndef PLAYER_H
#define PLAYER_H
#include <SFML/Graphics.hpp>

class Player {
private:
    sf::Sprite sprite;
    sf::Texture texture;
    bool isJumping;
    float velocityY;
    sf::Clock animationClock;
    int currentFrame;

public:
    bool isDucking;
    Player();
    void handleInput(sf::Event& event);
    void update(float dt);
    void draw(sf::RenderWindow& window);
    void setDucking(bool ducking);
    sf::FloatRect getBounds() const;
};
#endif