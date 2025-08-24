#include "gui.h"
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <fstream>
#include <sstream>
#include <iostream>

GUI::GUI(int size) : boardSize(size), score(0) {
    window.create(sf::VideoMode(600, 700), "Game 2048");
    font.loadFromFile("Times New Romance.ttf");

    scoreText.setFont(font);
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(sf::Color::Black);
    scoreText.setPosition(20, 20);

    board.assign(boardSize, std::vector<int>(boardSize, 0));
    generateTile();
    generateTile();
}

// =================== LOGIN SCREEN ===================
bool GUI::loginScreen() {
    std::string username, password;
    sf::Text userText, passText, infoText;
    userText.setFont(font);
    passText.setFont(font);
    infoText.setFont(font);

    userText.setCharacterSize(24);
    passText.setCharacterSize(24);
    infoText.setCharacterSize(20);

    userText.setPosition(50, 100);
    passText.setPosition(50, 150);
    infoText.setPosition(50, 50);

    infoText.setString("Dang nhap de tiep tuc");

    bool enteringUsername = true;
    bool showError = false;
    sf::Clock errorClock;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return false;
            }

            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                return false;
            }

            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode == 8) { // Backspace
                    if (enteringUsername) {
                        if (!username.empty()) username.pop_back();
                    } else {
                        if (!password.empty()) password.pop_back();
                    }
                } else if (event.text.unicode == 13) { // Enter
                    if (enteringUsername) {
                        enteringUsername = false;
                    } else {
                        // Check login
                        if (username == "admin" && password == "123") {
                            return true;
                        } else {
                            showError = true;
                            errorClock.restart();
                            username.clear();
                            password.clear();
                            enteringUsername = true;
                        }
                    }
                } else if (event.text.unicode >= 32 && event.text.unicode <= 126) { 
                    // Chỉ nhận ký tự in được ASCII
                    char c = static_cast<char>(event.text.unicode);
                    if (enteringUsername)
                        username += c;
                    else
                        password += c;
                }
            }
        }

        // Tắt thông báo lỗi sau 2 giây
        if (showError && errorClock.getElapsedTime().asSeconds() > 2) {
            showError = false;
        }

        // Cập nhật text hiển thị
        userText.setString("Username: " + username);
        passText.setString("Password: " + std::string(password.size(), '*'));

        window.clear(sf::Color(200, 200, 200));
        window.draw(infoText);
        window.draw(userText);
        window.draw(passText);

        if (showError) {
            sf::Text errorMsg("Sai tai khoan hoac mat khau!", font, 20);
            errorMsg.setFillColor(sf::Color::Red);
            errorMsg.setPosition(50, 200);
            window.draw(errorMsg);
        }

        window.display();
    }

    return false;
}

// =================== RUN ===================
void GUI::run() {
    if (!loginScreen()) return; // Nếu login thất bại thì thoát

    while (window.isOpen()) {
        processEvents();
        window.clear(sf::Color::White);
        drawBoard();
        drawScore();
        window.display();
    }
}

// =================== PROCESS EVENTS ===================
void GUI::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) window.close();
        if (event.type == sf::Event::KeyPressed) {
            handleKeyPress(event.key.code);
        }
    }
}

// =================== HANDLE KEY ===================
void GUI::handleKeyPress(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Left) moveLeft();
    else if (key == sf::Keyboard::Right) moveRight();
    else if (key == sf::Keyboard::Up) moveUp();
    else if (key == sf::Keyboard::Down) moveDown();
}

// =================== GAME LOGIC ===================
void GUI::generateTile() {
    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            if (board[i][j] == 0) {
                board[i][j] = 2;
                return;
            }
        }
    }
}

bool GUI::isGameOver() {
    return false; // Tạm thời
}

bool GUI::moveLeft() {
    return false; // Tạm thời
}

bool GUI::moveRight() {
    return false; // Tạm thời
}

bool GUI::moveUp() {
    return false; // Tạm thời
}

bool GUI::moveDown() {
    return false; // Tạm thời
}

// =================== DRAW ===================
void GUI::drawBoard() {
    sf::RectangleShape rect(sf::Vector2f(100, 100));
    rect.setFillColor(sf::Color(180, 180, 180));
    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            rect.setPosition(50 + j * 110, 100 + i * 110);
            window.draw(rect);
        }
    }
}

void GUI::drawScore() {
    scoreText.setString("Score: " + std::to_string(score));
    window.draw(scoreText);
}

// =================== GETTER / SETTER ===================
void GUI::setBoard(const std::vector<std::vector<int>>& newBoard) {
    board = newBoard;
}

const std::vector<std::vector<int>>& GUI::getBoard() const {
    return board;
}

void GUI::setScore(int s) {
    score = s;
}

int GUI::getScore() const {
    return score;
}
