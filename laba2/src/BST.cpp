#include "../include/BST.h"

TNode::TNode(int v) : val(v), left(nullptr), right(nullptr) {}
BST::BST() : root(nullptr) {}
BST::~BST() { clearHelper(root); }

void BST::clearHelper(TNode* node) {
    if (!node) return;
    clearHelper(node->left); 
    clearHelper(node->right); delete node;
}

int BST::insertHelper(TNode*& node, int val, int depth) {
    if (!node) { node = new TNode(val); return depth; }
    if (val == node->val) return -1;
    if (val < node->val) return insertHelper(node->left, val, depth + 1);
    return insertHelper(node->right, val, depth + 1);
}

int BST::insert(int val) { return insertHelper(root, val, 1); }