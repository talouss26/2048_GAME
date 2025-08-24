#include "MainMenu.h"
#include "gui.h"
#include "Player.h"
#include <vector>
#include <iostream>

MainMenu::MainMenu() : window(sf::VideoMode(800, 600), "Main Menu") {
    window.setFramerateLimit(60);

    font.loadFromFile("Times New Romance.ttf");

    backgroundTexture.loadFromFile("background.jpg");
    if (backgroundTexture.getSize().x) {
        background.setTexture(backgroundTexture);
        background.setScale(
            800.f / backgroundTexture.getSize().x,
            600.f / backgroundTexture.getSize().y
        );
    }

    title.setFont(font);
    title.setString("2048 MENU");
    title.setFillColor(sf::Color::Black);
    title.setCharacterSize(30);
    title.setPosition(120, 20);

    auto setupButton = [&](sf::RectangleShape& button, sf::Text& label, const std::string& text, float y) {
        button.setSize(sf::Vector2f(250, 50));
        button.setPosition(75, y);
        button.setFillColor(sf::Color(100, 100, 200));

        label.setFont(font);
        label.setString(text);
        label.setCharacterSize(20);
        label.setFillColor(sf::Color::White);
        // canh giữa theo nút
        sf::FloatRect b = button.getGlobalBounds();
        sf::FloatRect t = label.getLocalBounds();
        label.setOrigin(t.left + t.width/2.f, t.top + t.height/2.f);
        label.setPosition(b.left + b.width/2.f, b.top + b.height/2.f - 2);
    };

    setupButton(play4x4Btn,     play4x4Text,     "Choi che do 4x4",   80);
    setupButton(play10x10Btn,   play10x10Text,   "Choi che do 10x10", 150);
    setupButton(leaderboardBtn, leaderboardText, "Bang xep hang",     220);
    setupButton(exitBtn,        exitText,        "Thoat",             290);
}

void MainMenu::run(const std::string& username, Node* root) {
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));

                auto playMode = [&](int size) {
                    window.setVisible(false);

                    GUI game(size);
                    int score = 0;
                    std::vector<std::vector<int>> board;

                    // Tải save (nếu có). Hàm loadGame(username, score, board) dùng chung 1 file,
                    // nên nếu board không cùng kích thước với size hiện tại sẽ bỏ qua để tránh hiển thị lệch.
                    if (loadGame(username, score, board)) {
                        if (!board.empty() && (int)board.size() == size && (int)board[0].size() == size) {
                            game.setBoard(board);
                            game.setScore(score);
                        }
                    }

                    game.run();

                    // Lưu game theo user (giữ nguyên tên hàm đã có)
                    saveGame(username, game.getScore(), game.getBoard());

                    // Cập nhật điểm cao nhất của user
                    if (Node* user = searchUser(root, username)) {
                        if (game.getScore() > user->score) user->score = game.getScore();
                    }

                    window.setVisible(true);
                };

                if (play4x4Btn.getGlobalBounds().contains(mouse)) {
                    playMode(4);
                }
                if (play10x10Btn.getGlobalBounds().contains(mouse)) {
                    playMode(10);
                }

                if (leaderboardBtn.getGlobalBounds().contains(mouse)) {
                    std::vector<Node> topUsers = getTopUsers(root);
                    sf::RenderWindow lbWindow(sf::VideoMode(400, 400), "Bang xep hang");
                    lbWindow.setFramerateLimit(60);

                    sf::Text lbTitle, lbText;
                    lbTitle.setFont(font);
                    lbTitle.setString("Top nguoi choi");
                    lbTitle.setCharacterSize(24);
                    lbTitle.setPosition(100, 10);

                    lbText.setFont(font);
                    lbText.setCharacterSize(20);
                    lbText.setPosition(40, 60);

                    std::string display;
                    size_t count = (topUsers.size() < 10) ? topUsers.size() : 10;
                    for (size_t i = 0; i < count; ++i) {
                        display += std::to_string(i + 1) + ". " + topUsers[i].username + " - " + std::to_string(topUsers[i].score) + "\n";
                    }
                    lbText.setString(display);

                    while (lbWindow.isOpen()) {
                        sf::Event e;
                        while (lbWindow.pollEvent(e)) {
                            if (e.type == sf::Event::Closed)
                                lbWindow.close();
                        }
                        lbWindow.clear(sf::Color(220, 220, 220));
                        lbWindow.draw(lbTitle);
                        lbWindow.draw(lbText);
                        lbWindow.display();
                    }
                }

                if (exitBtn.getGlobalBounds().contains(mouse)) {
                    window.close();
                }
            }
        }

        window.clear(sf::Color(180, 180, 180));
        if (backgroundTexture.getSize().x) window.draw(background);
        window.draw(title);

        window.draw(play4x4Btn);       window.draw(play4x4Text);
        window.draw(play10x10Btn);     window.draw(play10x10Text);
        window.draw(leaderboardBtn);   window.draw(leaderboardText);
        window.draw(exitBtn);          window.draw(exitText);

        window.display();
    }
}
