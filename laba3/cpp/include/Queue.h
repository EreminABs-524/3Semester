#pragma once
#include <string>
#include <iostream>
#include <sstream>

struct QNode {
    std::string val;
    QNode* next;
    QNode(const std::string& v);
};

class Queue {
private:
    QNode* head;
    QNode* tail;
    int sz;

public:
    Queue();
    ~Queue();
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void push(const std::string& val);
    std::string pop();
    std::string front() const;
    bool empty() const;
    int getSize() const;
    void print() const;

    void serializeText(const std::string& filename) const;
    void deserializeText(const std::string& filename);
    void serializeBinary(const std::string& filename) const;
    void deserializeBinary(const std::string& filename);
};