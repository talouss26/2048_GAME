#include "Libary.h"
#include "Player.h"
#include <fstream>
#include <sstream>
#include <functional>
#include <filesystem>
#include <limits>

namespace fs = std::filesystem;

unsigned int hashPassword(const std::string& password)
{
    unsigned int hash = 0;
    for (char ch : password) {
        hash = (hash * 31) ^ static_cast<unsigned char>(ch);
    }
    return hash;
}

Node* insertUser(Node* root, std::string username, unsigned int hashedPassword) {
    if (root == nullptr)
        return new Node(username, hashedPassword);

    if (username < root->username)
        root->left = insertUser(root->left, username, hashedPassword);
    else if (username > root->username)
        root->right = insertUser(root->right, username, hashedPassword);

    return root;
}

bool authenticate(Node* root, std::string username, unsigned int hashedPassword) {
    if (root == nullptr)
        return false;

    if (username == root->username)
        return root->hashedPassword == hashedPassword;

    if (username < root->username)
        return authenticate(root->left, username, hashedPassword);
    else
        return authenticate(root->right, username, hashedPassword);
}

Node* searchUser(Node* root, const std::string& username) {
    if (!root) return root;
    if (root->username == username) return root;
    return (username < root->username) ? searchUser(root->left, username) : searchUser(root->right, username);
}

bool saveGame(const std::string& username, int score, const std::vector<std::vector<int>>& board) {
    try {
        fs::create_directories("saves");
        std::ofstream out("saves/" + username + ".save");
        if (!out) return false;

        out << "score: " << score << "\n";
        out << "board:\n";
        for (const auto& row : board) {
            for (int val : row) out << val << ' ';
            out << '\n';
        }
        return true;
    } catch (...) {
        return false;
    }
}

bool loadGame(const std::string& username, int& score, std::vector<std::vector<int>>& board) {
    std::ifstream in("saves/" + username + ".save");
    if (!in) return false;

    std::string line;
    if (!std::getline(in, line)) return false;

    if (line.rfind("score:", 0) == 0) {
        try {
            score = std::stoi(line.substr(6));
        } catch (...) {
            score = 0;
        }
    }

    if (!std::getline(in, line)) return false; // "board:"
    board.clear();

    while (std::getline(in, line)) {
        std::istringstream iss(line);
        std::vector<int> row;
        int val;
        while (iss >> val) row.push_back(val);
        if (!row.empty()) board.push_back(std::move(row));
    }
    return !board.empty();
}

bool login(Node* root, const std::string& username, const std::string& password)
{
    unsigned int hash = hashPassword(password);
    if (authenticate(root, username, hash)) {
        return true;
    }
    if (searchUser(root, username)) {
        return false;
    }
    return false;
}

bool registerUser(Node*& root, const std::string& username, const std::string& password)
{
    if (username.empty() || password.empty()) return false;
    if (searchUser(root, username)) return false;

    unsigned int hash = hashPassword(password);
    root = insertUser(root, username, hash);
    return true;
}

void saveAllUsersBinary(Node* root, const std::string& filename) {
    std::ofstream out(filename, std::ios::binary);
    if (!out) return;

    std::function<void(Node*)> save = [&](Node* node) {
        if (!node) return;

        size_t nameLen = node->username.size();
        out.write(reinterpret_cast<char*>(&nameLen), sizeof(size_t));
        out.write(node->username.c_str(), nameLen);

        out.write(reinterpret_cast<char*>(&node->hashedPassword), sizeof(unsigned int));
        out.write(reinterpret_cast<char*>(&node->score), sizeof(int));

        save(node->left);
        save(node->right);
    };

    save(root);
    out.close();
}

Node* loadAllUsersBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) return nullptr;

    Node* root = nullptr;

    while (in.peek() != EOF) {
        size_t nameLen = 0;
        in.read(reinterpret_cast<char*>(&nameLen), sizeof(size_t));
        if (!in) break;

        std::string username(nameLen, '\0');
        in.read(&username[0], nameLen);
        if (!in) break;

        unsigned int hashedPassword = 0;
        int score = 0;

        in.read(reinterpret_cast<char*>(&hashedPassword), sizeof(unsigned int));
        in.read(reinterpret_cast<char*>(&score), sizeof(int));
        if (!in) break;

        // tạo node & chèn vào BST
        Node* newNode = new Node(username, hashedPassword);
        newNode->score = score;
        root = insertUser(root, username, hashedPassword);
        // chèn xong thì phải gán điểm vào node đúng username
        if (Node* just = searchUser(root, username)) just->score = score;
    }

    in.close();
    return root;
}

void bubbleSort(std::vector<Node>& nodes) {
    size_t n = nodes.size();
    bool swapped;
    for (size_t i = 0; i < n; ++i) {
        swapped = false;
        for (size_t j = 0; j + 1 < n - i; ++j) {
            if (nodes[j].score < nodes[j + 1].score) {
                std::swap(nodes[j], nodes[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void traverseTree(Node* node, std::vector<Node>& nodes) {
    if (node == nullptr) return;
    nodes.push_back(*node);
    traverseTree(node->left, nodes);
    traverseTree(node->right, nodes);
}

std::vector<Node> getTopUsers(Node* root) {
    std::vector<Node> nodes;
    traverseTree(root, nodes);
    bubbleSort(nodes);
    return nodes;
}
