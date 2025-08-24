#include <SFML/Graphics.hpp>
#include "Player.h"
#include "LoginScreen.h"
#include "MainMenu.h"
#include <iostream>
#include <random>
#include <ctime>

int main() {
    // Seed RNG 1 lần cho toàn bộ app (nếu code khác còn dùng rand)
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    (void)std::random_device{}(); // kích hoạt entropy hệ thống, không bắt buộc

    Node* root = loadAllUsersBinary("users.dat");
    std::string currentUser;

    try {
        LoginScreen loginScreen;
        if (!loginScreen.run(currentUser, root)) {
            saveAllUsersBinary(root, "users.dat");
            return 0;
        }
    } catch (const std::exception& e) {
        std::cerr << "Loi khoi tao LoginScreen: " << e.what() << "\n";
        saveAllUsersBinary(root, "users.dat");
        return 1;
    }

    try {
        MainMenu mainMenu;
        mainMenu.run(currentUser, root);
    } catch (const std::exception& e) {
        std::cerr << "Loi MainMenu: " << e.what() << "\n";
    }

    saveAllUsersBinary(root, "users.dat");
    return 0;
}
