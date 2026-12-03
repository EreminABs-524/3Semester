#pragma once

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
public:
    BST();
    ~BST();
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    int insert(int val);
};