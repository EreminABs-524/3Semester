#pragma once
#include <string>
#include <iostream>

struct StNode {
    std::string val;
    StNode* next;
    StNode(const std::string& v);
};

class Stack {
private:
    StNode* head;
    int sz;

public:
    Stack();
    ~Stack();
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const std::string& val);
    std::string pop();
    std::string top() const;
    bool empty() const;
    int getSize() const;
    void print() const;

    void serializeText(const std::string& filename) const;
    void deserializeText(const std::string& filename);
    void serializeBinary(const std::string& filename) const;
    void deserializeBinary(const std::string& filename);
};