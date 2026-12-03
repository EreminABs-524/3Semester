#include "../include/Stack.h"

StNode::StNode(const std::string& v) : val(v), next(nullptr) {}
Stack::Stack() : head(nullptr) {}
Stack::~Stack() {
    while (head) { StNode* t = head; head = head->next; delete t; }
}
void Stack::push(const std::string& val) {
    StNode* node = new StNode(val); node->next = head; head = node;
}
std::string Stack::pop() {
    if (!head) return "EMPTY";
    StNode* t = head; std::string v = head->val; head = head->next; delete t; return v;
}
std::string Stack::top() const { return head ? head->val : "EMPTY"; }
bool Stack::empty() const { return head == nullptr; }