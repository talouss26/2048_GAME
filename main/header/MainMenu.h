#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Player.h"

class MainMenu {
private:
    sf::RenderWindow window;
    sf::Font font;
    sf::Text title;

    sf::RectangleShape play4x4Btn, play10x10Btn, leaderboardBtn, exitBtn;
    sf::Text play4x4Text, play10x10Text, leaderboardText, exitText;

    sf::Texture backgroundTexture;
    sf::Sprite background;
public:
    MainMenu();
    void run(const std::string& username, Node* root);
};
