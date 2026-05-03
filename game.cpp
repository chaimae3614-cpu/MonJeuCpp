#include "game.h"
#include <iostream>

Game::Game() : timeLeft(120.0f), distanceToBunker(3000.0f), state(GameState::MENU),
selectedMenuIndex(0), spawnTimer(0.0f), roadOffset(0.0f),
showBunker(false), score(0) {
    initWindow();
    initUI();

    
    roadTexture.loadFromFile("Assets/Textures/background_road.png");
    roadSprite.setTexture(roadTexture);
    roadSprite.setTextureRect(sf::IntRect(0, 0, 800, 600));

    bunkerTexture.loadFromFile("Assets/Textures/bunker.png");
    bunkerSprite.setTexture(bunkerTexture);
    bunkerSprite.setScale(0.75f, 0.75f);
    bunkerSprite.setPosition(950.f, 200.f);

    coinTexture.loadFromFile("Assets/Textures/coins.png");
}

void Game::initWindow() {
    window.create(sf::VideoMode(800, 600), "Mission Bunker ");
    window.setFramerateLimit(60);
}

void Game::initUI() {
    font.loadFromFile("Assets/Fonts/arial.ttf");
    std::string options[] = { "JOUER", "A PROPOS", "QUITTER" };
    for (int i = 0; i < 3; i++) {
        menuText[i].setFont(font);
        menuText[i].setString(options[i]);
        menuText[i].setCharacterSize(50);
        menuText[i].setOutlineThickness(3);
    }
    menuText[0].setFillColor(sf::Color::Yellow);

    uiText.setFont(font);
    uiText.setCharacterSize(22);
    uiText.setFillColor(sf::Color::Yellow);
    uiText.setPosition(25.f, 22.f);

    scoreText.setFont(font);
    scoreText.setCharacterSize(22);
    scoreText.setFillColor(sf::Color::Cyan);
    scoreText.setPosition(630.f, 22.f);
}

void Game::resetGame() {
    timeLeft = 120.0f;
    distanceToBunker = 3000.0f;
    score = 0;
    showBunker = false;
    bunkerSprite.setPosition(950.f, 330.f);
    obstacles.clear();
    coins.clear();
    state = GameState::PLAYING;
}

void Game::handleInput() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) window.close();

        if (state == GameState::MENU) {
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Up) {
                    menuText[selectedMenuIndex].setFillColor(sf::Color::White);
                    selectedMenuIndex = (selectedMenuIndex - 1 + 3) % 3;
                    menuText[selectedMenuIndex].setFillColor(sf::Color::Yellow);
                }
                if (event.key.code == sf::Keyboard::Down) {
                    menuText[selectedMenuIndex].setFillColor(sf::Color::White);
                    selectedMenuIndex = (selectedMenuIndex + 1) % 3;
                    menuText[selectedMenuIndex].setFillColor(sf::Color::Yellow);
                }
                if (event.key.code == sf::Keyboard::Return) {
                    if (selectedMenuIndex == 0) resetGame();
                    if (selectedMenuIndex == 1) state = GameState::ABOUT;
                    if (selectedMenuIndex == 2) window.close();
                }
            }
        }
        else if (state == GameState::PLAYING) {
            player.handleInput(event);
        }
        else {
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
                state = GameState::MENU;
        }

        if (state == GameState::PLAYING) {
            player.setDucking(sf::Keyboard::isKeyPressed(sf::Keyboard::Down));
        }
    }
}
void Game::update(float dt) {
    if (state == GameState::PLAYING) {
        player.update(dt);
        timeLeft -= dt;
        distanceToBunker -= 100.0f * dt;

        
        if (distanceToBunker <= 200.0f) {
            showBunker = true;
            bunkerSprite.move(-450.f * dt, 0.f);
        }

        if (timeLeft <= 0) state = GameState::GAME_OVER;
        if (distanceToBunker <= 0) state = GameState::WIN;

        roadOffset += 450.f * dt;
        roadSprite.setTextureRect(sf::IntRect((int)roadOffset, 0, 800, 600));

        spawnTimer += dt;
        if (spawnTimer >= 1.4f && distanceToBunker > 250.0f) {
            int type = rand() % 3;

            if (type == 2) { 
        
                obstacles.push_back(std::make_unique<Obstacle>(850.f, 380.f, "Assets/Textures/obstacle_bat.png"));
            }
            else {
                float yPos = (type == 0) ? 440.f : 480.f;

                std::string path = (type == 0) ? "Assets/Textures/obstacle_barrier.png" : "Assets/Textures/obstacle_cone.png";
                obstacles.push_back(std::make_unique<Obstacle>(850.f, yPos, path));
            }

            for (int i = 0; i < 2; i++) {
                coins.push_back(std::make_unique<Coin>(950.f + (i * 70.f), 350.f, coinTexture));
            }
            spawnTimer = 0;
        }

        for (int i = 0; i < (int)obstacles.size(); i++) {
            obstacles[i]->update(dt);
            if (player.getBounds().intersects(obstacles[i]->getBounds())) {
                if (obstacles[i]->getPositionY() < 400.f && player.isDucking) {
                }
                else {
                    state = GameState::GAME_OVER;
                }
            }
            if (obstacles[i]->getPositionX() < -100) obstacles.erase(obstacles.begin() + i);
        }

        for (int i = 0; i < (int)coins.size(); i++) {
            coins[i]->update(dt);
            if (player.getBounds().intersects(coins[i]->getBounds())) {
                score += 10;
                coins.erase(coins.begin() + i);
                continue;
            }
            if (coins[i]->getPositionX() < -100) coins.erase(coins.begin() + i);
        }

        uiText.setString("Temps: " + std::to_string((int)timeLeft) + "s | Dist: " + std::to_string((int)distanceToBunker) + "m");
        scoreText.setString("Score: " + std::to_string(score));
    }
}
void Game::render() {
    window.clear();
    window.draw(roadSprite);

    if (state == GameState::MENU) {
        sf::RectangleShape overlay(sf::Vector2f(800.f, 600.f));
        overlay.setFillColor(sf::Color(0, 0, 0, 150));
        window.draw(overlay);
        for (int i = 0; i < 3; i++) {
            menuText[i].setPosition(400.f - (menuText[i].getGlobalBounds().width / 2.f), 200.f + (i * 90.f));
            window.draw(menuText[i]);
        }
    }
    else if (state == GameState::PLAYING) {
        sf::RectangleShape uiBar(sf::Vector2f(770.f, 45.f));
        uiBar.setFillColor(sf::Color(0, 0, 0, 160));
        uiBar.setOutlineThickness(1);
        uiBar.setOutlineColor(sf::Color(255, 255, 255, 80));
        uiBar.setPosition(15.f, 12.f);
        window.draw(uiBar);

        if (showBunker) window.draw(bunkerSprite);
        player.draw(window);
        for (auto& obs : obstacles) obs->draw(window);
        for (auto& c : coins) c->draw(window);
        window.draw(uiText);
        window.draw(scoreText);
    }
    else if (state == GameState::ABOUT) {
        sf::RectangleShape abBg(sf::Vector2f(800.f, 600.f));
        abBg.setFillColor(sf::Color(0, 0, 0, 230));
        window.draw(abBg);
        sf::Text abTxt; abTxt.setFont(font); abTxt.setCharacterSize(20);
        abTxt.setFillColor(sf::Color::White);

        std::string content = "--- MISSION BUNKER ---\n\n"

           " Atteignez le bunker avant la fin du temps !\n\n"

            "Commandes :\n"
        "Fleche Haut : Saute\n"
           " Fleche Bas : S'accroupir\n\n"

            "Evitez les obstacles et collectez les pieces.\n"
            "Chaque piece rapporte 10 points.\n\n"

            "Réaliser par : Chaimae OUAKRIM & Wahiba ZITOUNI\n"
            "Module POO - C++ | FSSM 2025 / 2026\n\n"

            "Appuyez sur ECHAP pour revenir.";
        abTxt.setString(content);
        abTxt.setPosition(150.f, 150.f);
        window.draw(abTxt);
    }
    else if (state == GameState::WIN || state == GameState::GAME_OVER) {
        sf::Text msg; msg.setFont(font); msg.setCharacterSize(60);
        msg.setString(state == GameState::WIN ? "YOU WIN" : "GAME OVER");
        msg.setPosition(400.f - (msg.getGlobalBounds().width / 2.f), 250.f);
        window.draw(msg);
    }
    window.display();
}

void Game::run() {
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        handleInput();
        update(dt);
        render();
    }
}