#pragma once
#include <string>

struct DNode {
    std::string val;
    DNode* prev;
    DNode* next;
    DNode(const std::string& v);
};

class DoublyList {
private:
    DNode* head;
    DNode* tail;
    int sz;

public:
    DoublyList();
    ~DoublyList();
    DoublyList(const DoublyList&) = delete;
    DoublyList& operator=(const DoublyList&) = delete;

    void pushHead(const std::string& val);
    void pushTail(const std::string& val);
    bool pushBefore(const std::string& ref, const std::string& val);
    bool pushAfter(const std::string& ref, const std::string& val);
    bool delHead();
    bool delTail();
    bool delValue(const std::string& val);
    bool delBefore(const std::string& ref);
    bool delAfter(const std::string& ref);
    std::string getHead() const;
    std::string getTail() const;
    std::string getIndex(int idx) const;
    int search(const std::string& val) const;
    int getSize() const;
    void print() const;
    void printReverse() const;

    void serializeText(const std::string& filename) const;
    void deserializeText(const std::string& filename);
    void serializeBinary(const std::string& filename) const;
    void deserializeBinary(const std::string& filename);
};