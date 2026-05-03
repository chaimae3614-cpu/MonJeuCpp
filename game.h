#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "player.h"
#include "obstacle.h"

class Coin {
private:
    sf::Sprite sprite;
public:
    Coin(float x, float y, const sf::Texture& tex) {
        sprite.setTexture(tex);
        sprite.setScale(0.12f, 0.12f);
        sprite.setPosition(x, y);
    }
    void update(float dt) { sprite.move(-450.f * dt, 0.f); }
    void draw(sf::RenderWindow& window) { window.draw(sprite); }
    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
    float getPositionX() { return sprite.getPosition().x; }
};

enum class GameState { MENU, PLAYING, ABOUT, GAME_OVER, WIN };

class Game {
private:
    sf::RenderWindow window;
    GameState state;
    Player player;
    std::vector<std::unique_ptr<Obstacle>> obstacles;
    std::vector<std::unique_ptr<Coin>> coins;

    sf::Texture roadTexture;
    sf::Sprite roadSprite;
    sf::Texture bunkerTexture;
    sf::Sprite bunkerSprite;
    sf::Texture coinTexture;

    sf::Font font;
    sf::Text menuText[3];
    sf::Text uiText;
    sf::Text scoreText;

    float timeLeft;
    float distanceToBunker;
    int score;
    int selectedMenuIndex;
    float spawnTimer;
    float roadOffset;
    bool showBunker;
    sf::Clock clock;

    void initWindow();
    void initUI();
    void resetGame();
    void handleInput();
    void update(float dt);
    void render();

public:
    Game();
    void run();
};

#endif