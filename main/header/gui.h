#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class GUI {
private:
    // ===================== THUỘC TÍNH =====================
    sf::RenderWindow window;
    sf::Font font;
    sf::Text scoreText;
    sf::Texture backgroundTexture;
    sf::Sprite background;

    std::vector<std::vector<int>> board;
    int boardSize;
    int score;

    std::vector<std::vector<std::vector<int>>> history;      // undo
    std::vector<std::vector<std::vector<int>>> redoStack;    // redo
    std::vector<int> scoreHistory;
    std::vector<int> scoreRedo;

    sf::Text notifyText;
    sf::Clock notifyClock;
    bool showNotification = false;

    // ===================== HÀM RIÊNG (PRIVATE) =====================
    void processEvents();
    void handleMouseClick(sf::Vector2i mousePos);
    void handleKeyPress(sf::Keyboard::Key key);

    void undo();
    void redo();

    void drawTiles();
    void drawButtons();
    void drawScore();
    void drawNotification();

    void saveGame(const std::string& filename = "savegame.txt");
    void loadGame(const std::string& filename);

    // ===================== LOGIN =====================
    bool loginScreen(); // xử lý màn hình login, private helper

public:
    // ===================== HÀM PUBLIC =====================
    GUI(int size = 4);

    void run();

    // Logic game
    void generateTile();
    bool isGameOver();
    bool moveLeft();
    bool moveRight();
    bool moveUp();
    bool moveDown();

    // Vẽ
    void drawBoard();

    // Getter/Setter
    void setBoard(const std::vector<std::vector<int>>& newBoard);
    const std::vector<std::vector<int>>& getBoard() const;

    void setScore(int s);
    int getScore() const;
};
