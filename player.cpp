
#include "player.h"

Player::Player() : isJumping(false), isDucking(false), velocityY(0.0f), currentFrame(0) {
    texture.loadFromFile("Assets/Textures/player_runn.png");
    sprite.setTexture(texture);

    int startY = 65; 
    int frameW = texture.getSize().x / 4;
    int frameH = (texture.getSize().y - startY) / 2;

    sprite.setTextureRect(sf::IntRect(0, startY, frameW, frameH));
    sprite.setOrigin(frameW / 2.f, (float)frameH);
    sprite.setPosition(150.f, 530.f); 
}

void Player::handleInput(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Up && !isJumping && !isDucking) {
        isJumping = true;
        velocityY = -1100.0f;
        isDucking = false;
    }
}

void Player::update(float dt) {
    if (isJumping) {
        velocityY += 2500.0f * dt;
        sprite.move(0.f, velocityY * dt);
        if (sprite.getPosition().y >= 530.f) {
            sprite.setPosition(150.f, 530.f);
            isJumping = false;
            velocityY = 0.0f;
        }
    }

    if (!isJumping && !isDucking) {
        if (animationClock.getElapsedTime().asSeconds() > 0.09f) {
            currentFrame = (currentFrame + 1) % 8;
            int startY = 65;
            int frameW = texture.getSize().x / 4;
            int frameH = (texture.getSize().y - startY) / 2;
            int x = (currentFrame % 4) * frameW;
            int y = startY + ((currentFrame / 4) * frameH);
            sprite.setTextureRect(sf::IntRect(x, y, frameW, frameH));
            animationClock.restart();
        }
    }

    if (isDucking) {
        sprite.setScale(1.0f, 0.6f);
    }
    else {
        sprite.setScale(1.0f, 1.0f);
    }
}

void Player::setDucking(bool ducking) { if (!isJumping) isDucking = ducking; }
sf::FloatRect Player::getBounds() const { return sprite.getGlobalBounds(); }
void Player::draw(sf::RenderWindow& window) { window.draw(sprite); }