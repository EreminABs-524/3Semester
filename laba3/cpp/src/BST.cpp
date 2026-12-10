#include "../include/BST.h"
#include <queue>
#include <fstream>
#include <sstream>
#include <iostream>

TNode::TNode(int v) : val(v), left(nullptr), right(nullptr) {}

BST::BST() : root(nullptr) {}

BST::~BST() { clearHelper(root); }

void BST::clearHelper(TNode* node) {
    if (!node) return;
    clearHelper(node->left);
    clearHelper(node->right);
    delete node;
}

int BST::insertHelper(TNode*& node, int val, int depth) {
    if (!node) {
        node = new TNode(val);
        return depth;
    }
    if (val == node->val) return -1;
    if (val < node->val) return insertHelper(node->left, val, depth + 1);
    return insertHelper(node->right, val, depth + 1);
}

int BST::insert(int val) {
    return insertHelper(root, val, 1);
}

bool BST::search(int val) const {
    TNode* cur = root;
    while (cur) {
        if (val == cur->val) return true;
        if (val < cur->val) cur = cur->left;
        else cur = cur->right;
    }
    return false;
}

bool BST::isFullHelper(TNode* node) const {
    if (!node) return true;
    if ((node->left && !node->right) || (!node->left && node->right)) return false;
    return isFullHelper(node->left) && isFullHelper(node->right);
}

bool BST::isFull() const {
    return isFullHelper(root);
}

void BST::print() const {
    if (!root) { std::cout << "EMPTY\n"; return; }
    std::queue<TNode*> q;
    q.push(root);
    while (!q.empty()) {
        TNode* cur = q.front(); q.pop();
        if (cur) {
            std::cout << cur->val << " ";
            q.push(cur->left);
            q.push(cur->right);
        } else {
            std::cout << "# ";
        }
    }
    std::cout << "\n";
}

// Текстовая сериализация
void BST::serializeText(const std::string& filename) const {
    std::ofstream out(filename);
    if (!root) { out << "0\n"; out.close(); return; }
    std::queue<TNode*> q;
    q.push(root);
    std::vector<std::string> tokens;
    while (!q.empty()) {
        TNode* cur = q.front(); q.pop();
        if (cur) {
            tokens.push_back(std::to_string(cur->val));
            q.push(cur->left);
            q.push(cur->right);
        } else {
            tokens.push_back("#");
        }
    }
    out << tokens.size() << "\n";
    for (const auto& t : tokens) out << t << "\n";
    out.close();
}

// --- Текстовая десериализация ---
void BST::deserializeText(const std::string& filename) {
    std::ifstream in(filename);
    clearHelper(root); root = nullptr;
    int n; in >> n;
    if (n == 0) { in.close(); return; }
    std::vector<std::string> tokens;
    for (int i = 0; i < n; ++i) {  
        std::string s; in >> s;
        tokens.push_back(s);
    }
    root = new TNode(std::stoi(tokens[0]));
    std::queue<TNode*> q;
    q.push(root);
    int i = 1;        
    while (!q.empty() && i < n) {
        TNode* cur = q.front(); q.pop();
        if (i < n && tokens[i] != "#") {
            cur->left = new TNode(std::stoi(tokens[i]));
            q.push(cur->left);
        }
        i++;
        if (i < n && tokens[i] != "#") {
            cur->right = new TNode(std::stoi(tokens[i]));
            q.push(cur->right);
        }
        i++;
    }
    in.close();
}

// --- Бинарная сериализация ---
void BST::serializeBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!root) {
        int zero = 0;
        out.write(reinterpret_cast<const char*>(&zero), sizeof(int));
        out.close();
        return;
    }
    std::queue<TNode*> q;
    q.push(root);
    std::vector<int> tokens;
    std::vector<bool> is_null;
    while (!q.empty()) {
        TNode* cur = q.front(); q.pop();
        if (cur) {
            tokens.push_back(cur->val);
            is_null.push_back(false);
            q.push(cur->left);
            q.push(cur->right);
        } else {
            tokens.push_back(0);
            is_null.push_back(true);
        }
    }
    int n = static_cast<int>(tokens.size());
    out.write(reinterpret_cast<const char*>(&n), sizeof(int));
    for (int i = 0; i < n; ++i) { 
        char flag = is_null[i] ? 0 : 1;
        out.write(&flag, 1);
        if (flag) out.write(reinterpret_cast<const char*>(&tokens[i]), sizeof(int));
    }
    out.close();
}

// --- Бинарная десериализация ---
void BST::deserializeBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    clearHelper(root); root = nullptr;
    int n; in.read(reinterpret_cast<char*>(&n), sizeof(int));
    if (n == 0) { in.close(); return; }
    std::vector<int> vals(n);
    std::vector<bool> nulls(n);
    for (int i = 0; i < n; ++i) { 
        char flag; in.read(&flag, 1);
        nulls[i] = (flag == 0);
        if (!nulls[i]) in.read(reinterpret_cast<char*>(&vals[i]), sizeof(int));
    }
    root = new TNode(vals[0]);
    std::queue<TNode*> q;
    q.push(root);
    int i = 1;                 
    while (!q.empty() && i < n) {
        TNode* cur = q.front(); q.pop();
        if (i < n && !nulls[i]) {
            cur->left = new TNode(vals[i]);
            q.push(cur->left);
        }
        i++;
        if (i < n && !nulls[i]) {
            cur->right = new TNode(vals[i]);
            q.push(cur->right);
        }
        i++;
    }
    in.close();
}