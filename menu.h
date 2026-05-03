
#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>
#include <vector>

class Menu {
private:
    int selectedItemIndex;
    sf::Font font;
    sf::Text menu[3];
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;

public:
    Menu(float width, float height);
    void draw(sf::RenderWindow& window);
    void moveUp();
    void moveDown();
    int getPressedItem() { return selectedItemIndex; }
};

#endif