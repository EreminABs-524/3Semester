#pragma once
#include <string>

struct StNode {
    std::string val;
    StNode* next;
    StNode(const std::string& v);
};

class Stack {
private:
    StNode* head;
public:
    Stack();
    ~Stack();
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const std::string& val);
    std::string pop();
    std::string top() const;
    bool empty() const;
};