#pragma once

struct Node {
	std::string username;
	unsigned int hashedPassword;
	int score;
	Node* left;
	Node* right;

	Node(std::string user, unsigned int hashPass) : username(user), hashedPassword(hashPass), score(0), left(nullptr), right(nullptr) {
	}
};


Node* searchUser(Node* root, const std::string& username);

//thêm người dùng vào tree
Node* insertUser(Node* root, std::string username, unsigned int hashedPassword);

//hàm xác thực
bool authenticate(Node* root, std::string username, unsigned int hashedPassword);

//băm mật khảu 
unsigned int hashPassword(const std::string& password);

//lưu dữ liệu người chơi
bool saveGame(const std::string& username, int score, const std::vector<std::vector<int>>& board);

bool loadGame(const std::string& username, int& score, std::vector<std::vector<int>>& board);

//Dăng nhập
bool login(Node* root, const std::string& username, const std::string& password);

//Đăng kí
bool registerUser(Node*& root, const std::string& username, const std::string& password);

unsigned int hashPassword(const std::string& password);

void saveAllUsersBinary(Node* root, const std::string& filename);

Node* loadAllUsersBinary(const std::string& filename);

void traverseTree(Node* node, std::vector<Node>& nodes);
void bubbleSort(std::vector<Node>& nodes);
std::vector<Node> getTopUsers(Node* root);