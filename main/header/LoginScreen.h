#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Player.h" // Dùng cho Node

class LoginScreen {
private:
    // --- Cửa sổ và tài nguyên ---
    sf::RenderWindow window;
    sf::Font font;
    sf::Texture backgroundTexture;
    sf::Sprite background;

    // --- Các thành phần giao diện ---
    sf::Text title;
    sf::Text message;

    sf::Text usernameLabel;
    sf::Text passwordLabel;

    sf::RectangleShape usernameBox;
    sf::RectangleShape passwordBox;

    sf::Text usernameText;
    sf::Text passwordText;

    sf::RectangleShape loginButton;
    sf::RectangleShape registerButton;
    sf::Text loginLabel;
    sf::Text registerLabel;

    // --- Dữ liệu người dùng nhập ---
    std::string usernameInput;
    std::string passwordInput;
    bool enteringUsername = true; // true: nhập username, false: nhập password

    // --- Hàm nội bộ ---
    void initWindow();
    void loadResources();
    void initUI();
    void handleEvents(std::string& usernameOut, Node*& root, bool& running);
    void handleTextInput(sf::Uint32 unicode);
    void handleButtonClick(std::string& usernameOut, Node*& root, bool& running);
    void draw();

public:
    LoginScreen();

    // Chạy màn hình đăng nhập
    bool run(std::string& usernameOut, Node*& root);

    // --- Getter ---
    std::string getUsername() const { return usernameInput; }
    std::string getPassword() const { return passwordInput; }
};
