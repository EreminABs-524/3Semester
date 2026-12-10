#include "../include/SinglyList.h"
#include <iostream>
#include <fstream>

SNode::SNode(const std::string& v) : val(v), next(nullptr) {}

SinglyList::SinglyList() : head(nullptr), tail(nullptr), sz(0) {}

SinglyList::~SinglyList() {
    while (head) {
        SNode* t = head;
        head = head->next;
        delete t;
    }
}

void SinglyList::pushHead(const std::string& val) {
    SNode* node = new SNode(val);
    node->next = head;
    head = node;
    if (!tail) tail = node;
    sz++;
}

void SinglyList::pushTail(const std::string& val) {
    SNode* node = new SNode(val);
    if (!head) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    sz++;
}

bool SinglyList::pushBefore(const std::string& ref, const std::string& val) {
    if (!head) return false;
    if (head->val == ref) {
        pushHead(val);
        return true;
    }
    SNode* cur = head;
    while (cur->next && cur->next->val != ref) cur = cur->next;
    if (cur->next) {
        SNode* node = new SNode(val);
        node->next = cur->next;
        cur->next = node;
        sz++;
        return true;
    }
    return false;
}

bool SinglyList::pushAfter(const std::string& ref, const std::string& val) {
    SNode* cur = head;
    while (cur && cur->val != ref) cur = cur->next;
    if (cur) {
        SNode* node = new SNode(val);
        node->next = cur->next;
        cur->next = node;
        if (cur == tail) tail = node;
        sz++;
        return true;
    }
    return false;
}

bool SinglyList::delHead() {
    if (!head) return false;
    SNode* t = head;
    head = head->next;
    if (!head) tail = nullptr;
    delete t;
    sz--;
    return true;
}

bool SinglyList::delTail() {
    if (!head) return false;
    if (head == tail) {
        delete head;
        head = tail = nullptr;
        sz--;
        return true;
    }
    SNode* cur = head;
    while (cur->next != tail) cur = cur->next;
    delete tail;
    tail = cur;
    tail->next = nullptr;
    sz--;
    return true;
}

bool SinglyList::delValue(const std::string& val) {
    if (!head) return false;
    if (head->val == val) return delHead();
    SNode* cur = head;
    while (cur->next && cur->next->val != val) cur = cur->next;
    if (cur->next) {
        SNode* t = cur->next;
        cur->next = t->next;
        if (t == tail) tail = cur;
        delete t;
        sz--;
        return true;
    }
    return false;
}

bool SinglyList::delBefore(const std::string& ref) {
    if (!head || head->val == ref || !head->next) return false;
    if (head->next->val == ref) return delHead();
    SNode* prev = head;
    SNode* cur = head->next;
    while (cur->next && cur->next->val != ref) {
        prev = cur;
        cur = cur->next;
    }
    if (cur->next) {
        prev->next = cur->next;
        delete cur;
        sz--;
        return true;
    }
    return false;
}

bool SinglyList::delAfter(const std::string& ref) {
    SNode* cur = head;
    while (cur && cur->val != ref) cur = cur->next;
    if (cur && cur->next) {
        SNode* t = cur->next;
        cur->next = t->next;
        if (t == tail) tail = cur;
        delete t;
        sz--;
        return true;
    }
    return false;
}

std::string SinglyList::getHead() const { return head ? head->val : "EMPTY"; }
std::string SinglyList::getTail() const { return tail ? tail->val : "EMPTY"; }

std::string SinglyList::getIndex(int idx) const {
    if (idx < 0 || idx >= sz) return "ERROR";
    SNode* cur = head;
    for (int i = 0; i < idx; ++i) cur = cur->next;
    return cur->val;
}

int SinglyList::search(const std::string& val) const {
    SNode* cur = head;
    int i = 0;
    while (cur) {
        if (cur->val == val) return i;
        cur = cur->next;
        i++;
    }
    return -1;
}

int SinglyList::getSize() const { return sz; }

void SinglyList::print() const {
    for (SNode* cur = head; cur; cur = cur->next) {
        std::cout << cur->val << " ";
    }
    std::cout << "\n";
}

void SinglyList::serializeText(const std::string& filename) const {
    std::ofstream out(filename);
    out << sz << "\n";
    for (SNode* cur = head; cur; cur = cur->next) {
        out << cur->val << "\n";
    }
    out.close();
}

void SinglyList::deserializeText(const std::string& filename) {
    std::ifstream in(filename);
    while (head) { SNode* t = head; head = head->next; delete t; }
    tail = nullptr; sz = 0;
    int n; in >> n;
    for (int i = 0; i < n; ++i) {
        std::string s; in >> s;
        pushTail(s);
    }
    in.close();
}

void SinglyList::serializeBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    out.write(reinterpret_cast<const char*>(&sz), sizeof(int));
    for (SNode* cur = head; cur; cur = cur->next) {
        int len = cur->val.length();
        out.write(reinterpret_cast<const char*>(&len), sizeof(int));
        out.write(cur->val.c_str(), len);
    }
    out.close();
}

void SinglyList::deserializeBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    while (head) { SNode* t = head; head = head->next; delete t; }
    tail = nullptr; sz = 0;
    int n; in.read(reinterpret_cast<char*>(&n), sizeof(int));
    for (int i = 0; i < n; ++i) {
        int len; in.read(reinterpret_cast<char*>(&len), sizeof(int));
        char* buf = new char[len]; in.read(buf, len);
        pushTail(std::string(buf, len));
        delete[] buf;
    }
    in.close();
}