#pragma once
#include <string>
#include <vector>

struct TNode {
    int val;
    TNode* left;
    TNode* right;
    TNode(int v);
};

class BST {
private:
    TNode* root;
    int insertHelper(TNode*& node, int val, int depth);
    void clearHelper(TNode* node);
    bool isFullHelper(TNode* node) const;

public:
    BST();
    ~BST();
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    int insert(int val);
    bool search(int val) const;
    bool isFull() const;
    void print() const;

    void serializeText(const std::string& filename) const;
    void deserializeText(const std::string& filename);
    void serializeBinary(const std::string& filename) const;
    void deserializeBinary(const std::string& filename);
};