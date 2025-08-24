#include "LoginScreen.h"
#include "Player.h"
#include <cctype>
#include <algorithm>
#include <stdexcept>

// -------------------- Constructor --------------------
LoginScreen::LoginScreen() {
    initWindow();
    loadResources();
    initUI();
}

// -------------------- Khởi tạo cửa sổ --------------------
void LoginScreen::initWindow() {
    window.create(sf::VideoMode(800, 600), "Game 2048 - Login");
    window.setFramerateLimit(60);
}

// -------------------- Tải tài nguyên --------------------
void LoginScreen::loadResources() {
    if (!font.loadFromFile("Times New Romance.ttf")) {
        throw std::runtime_error("Không thể tải font!");
    }
    if (!backgroundTexture.loadFromFile("background.jpg")) {
        // Không ném lỗi để người dùng vẫn đăng nhập được
    } else {
        background.setTexture(backgroundTexture);
        background.setScale(
            800.f / backgroundTexture.getSize().x,
            600.f / backgroundTexture.getSize().y
        );
    }
}

// -------------------- Khởi tạo UI --------------------
void LoginScreen::initUI() {
    // Tiêu đề
    title.setFont(font);
    title.setString("Dang nhap hoac Dang ky");
    title.setCharacterSize(28);
    title.setFillColor(sf::Color::Black);
    title.setPosition(220, 50);

    // Nhãn username
    usernameLabel.setFont(font);
    usernameLabel.setString("Ten dang nhap:");
    usernameLabel.setCharacterSize(20);
    usernameLabel.setFillColor(sf::Color::Black);
    usernameLabel.setPosition(150, 130);

    // Ô nhập username
    usernameBox.setSize(sf::Vector2f(400, 40));
    usernameBox.setPosition(300, 120);
    usernameBox.setFillColor(sf::Color::White);

    usernameText.setFont(font);
    usernameText.setCharacterSize(20);
    usernameText.setFillColor(sf::Color::Black);
    usernameText.setPosition(310, 125);

    // Nhãn password
    passwordLabel.setFont(font);
    passwordLabel.setString("Mat khau:");
    passwordLabel.setCharacterSize(20);
    passwordLabel.setFillColor(sf::Color::Black);
    passwordLabel.setPosition(150, 190);

    // Ô nhập password
    passwordBox.setSize(sf::Vector2f(400, 40));
    passwordBox.setPosition(300, 180);
    passwordBox.setFillColor(sf::Color::White);

    passwordText.setFont(font);
    passwordText.setCharacterSize(20);
    passwordText.setFillColor(sf::Color::Black);
    passwordText.setPosition(310, 185);

    // Nút Login
    loginButton.setSize(sf::Vector2f(150, 50));
    loginButton.setPosition(200, 260);
    loginButton.setFillColor(sf::Color(100, 200, 100));

    loginLabel.setFont(font);
    loginLabel.setString("Login");
    loginLabel.setCharacterSize(22);
    loginLabel.setFillColor(sf::Color::White);
    loginLabel.setPosition(245, 270);

    // Nút Register
    registerButton.setSize(sf::Vector2f(150, 50));
    registerButton.setPosition(450, 260);
    registerButton.setFillColor(sf::Color(100, 100, 250));

    registerLabel.setFont(font);
    registerLabel.setString("Register");
    registerLabel.setCharacterSize(22);
    registerLabel.setFillColor(sf::Color::White);
    registerLabel.setPosition(485, 270);

    // Thông báo
    message.setFont(font);
    message.setCharacterSize(20);
    message.setFillColor(sf::Color::Red);
    message.setPosition(250, 330);

    // Trạng thái
    enteringUsername = true;
    usernameInput.clear();
    passwordInput.clear();
}

// -------------------- Xử lý sự kiện --------------------
void LoginScreen::handleEvents(std::string& usernameOut, Node*& root, bool& running) {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            running = false;
            window.close();
        }
        if (event.type == sf::Event::TextEntered) {
            handleTextInput(event.text.unicode);
        }
        if (event.type == sf::Event::MouseButtonPressed) {
            handleButtonClick(usernameOut, root, running);
        }
    }
}

// -------------------- Xử lý nhập text --------------------
void LoginScreen::handleTextInput(sf::Uint32 unicode) {
    // Bộ lọc: chỉ cho ký tự in được và không phải control
    if (unicode == 8) { // backspace
        if (enteringUsername && !usernameInput.empty())
            usernameInput.pop_back();
        else if (!enteringUsername && !passwordInput.empty())
            passwordInput.pop_back();
        return;
    }
    if (unicode < 32 || unicode == 127) return; // bỏ control chars

    char entered = static_cast<char>(unicode);
    // Giới hạn độ dài để tránh tràn UI
    const size_t MAX_LEN = 24;

    if (std::isprint(static_cast<unsigned char>(entered))) {
        if (enteringUsername) {
            if (usernameInput.size() < MAX_LEN) usernameInput += entered;
        } else {
            if (passwordInput.size() < MAX_LEN) passwordInput += entered;
        }
    }
}

// -------------------- Xử lý click nút --------------------
void LoginScreen::handleButtonClick(std::string& usernameOut, Node*& root, bool& running) {
    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));

    if (usernameBox.getGlobalBounds().contains(mouse)) enteringUsername = true;
    if (passwordBox.getGlobalBounds().contains(mouse)) enteringUsername = false;

    auto trim = [](std::string s) {
        auto notspace = [](unsigned char c){ return !std::isspace(c); };
        s.erase(s.begin(), std::find_if(s.begin(), s.end(), notspace));
        s.erase(std::find_if(s.rbegin(), s.rend(), notspace).base(), s.end());
        return s;
    };

    if (loginButton.getGlobalBounds().contains(mouse)) {
        auto u = trim(usernameInput);
        auto p = trim(passwordInput);
        if (u.empty() || p.empty()) {
            message.setString("Vui long nhap day du!");
            return;
        }
        if (login(root, u, p)) {
            usernameOut = u;
            running = false;
            window.close();
        } else {
            message.setString("Sai tai khoan hoac mat khau!");
        }
    }

    if (registerButton.getGlobalBounds().contains(mouse)) {
        auto u = trim(usernameInput);
        auto p = trim(passwordInput);
        if (u.empty() || p.empty()) {
            message.setString("Username/Password khong duoc rong!");
            return;
        }
        if (registerUser(root, u, p)) {
            message.setString("Dang ky thanh cong!");
        } else {
            message.setString("Username da ton tai!");
        }
    }
}

// -------------------- Vẽ giao diện --------------------
void LoginScreen::draw() {
    // cập nhật hiển thị
    usernameText.setString(usernameInput);

    std::string masked(passwordInput.length(), '*');
    passwordText.setString(masked);

    window.clear(sf::Color(200, 200, 200));
    if (backgroundTexture.getSize().x) window.draw(background);

    window.draw(title);
    window.draw(usernameBox);
    window.draw(passwordBox);
    window.draw(usernameText);
    window.draw(passwordText);
    window.draw(loginButton);
    window.draw(registerButton);
    window.draw(loginLabel);
    window.draw(registerLabel);
    window.draw(message);
    window.draw(usernameLabel);
    window.draw(passwordLabel);

    // khung focus mảnh
    sf::RectangleShape focus;
    focus.setSize(sf::Vector2f(400, 40));
    focus.setFillColor(sf::Color::Transparent);
    focus.setOutlineThickness(2);
    focus.setOutlineColor(sf::Color(50,150,255));
    focus.setPosition(enteringUsername ? usernameBox.getPosition() : passwordBox.getPosition());
    window.draw(focus);

    window.display();
}

// -------------------- Hàm chạy chính --------------------
bool LoginScreen::run(std::string& usernameOut, Node*& root) {
    bool running = true;
    while (running && window.isOpen()) {
        handleEvents(usernameOut, root, running);
        draw();
    }
    return !usernameOut.empty();
}
