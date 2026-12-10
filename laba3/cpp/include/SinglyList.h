#pragma once
#include <string>

struct SNode {
    std::string val;
    SNode* next;
    SNode(const std::string& v);
};

class SinglyList {
private:
    SNode* head;
    SNode* tail;
    int sz;

public:
    SinglyList();
    ~SinglyList();
    SinglyList(const SinglyList&) = delete;
    SinglyList& operator=(const SinglyList&) = delete;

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

    void serializeText(const std::string& filename) const;
    void deserializeText(const std::string& filename);
    void serializeBinary(const std::string& filename) const;
    void deserializeBinary(const std::string& filename);
};