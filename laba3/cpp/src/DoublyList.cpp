#include "../include/DoublyList.h"
#include <iostream>
#include <fstream>

DNode::DNode(const std::string& v) : val(v), prev(nullptr), next(nullptr) {}

DoublyList::DoublyList() : head(nullptr), tail(nullptr), sz(0) {}

DoublyList::~DoublyList() {
    while (head) {
        DNode* t = head;
        head = head->next;
        delete t;
    }
}

void DoublyList::pushHead(const std::string& val) {
    DNode* node = new DNode(val);
    node->next = head;
    if (head) head->prev = node;
    head = node;
    if (!tail) tail = node;
    sz++;
}

void DoublyList::pushTail(const std::string& val) {
    DNode* node = new DNode(val);
    if (!head) {
        head = tail = node;
    } else {
        node->prev = tail;
        tail->next = node;
        tail = node;
    }
    sz++;
}

bool DoublyList::pushBefore(const std::string& ref, const std::string& val) {
    DNode* cur = head;
    while (cur && cur->val != ref) cur = cur->next;
    if (cur) {
        DNode* node = new DNode(val);
        node->prev = cur->prev;
        node->next = cur;
        if (cur->prev) cur->prev->next = node;
        else head = node;
        cur->prev = node;
        sz++;
        return true;
    }
    return false;
}

bool DoublyList::pushAfter(const std::string& ref, const std::string& val) {
    DNode* cur = head;
    while (cur && cur->val != ref) cur = cur->next;
    if (cur) {
        DNode* node = new DNode(val);
        node->prev = cur;
        node->next = cur->next;
        if (cur->next) cur->next->prev = node;
        else tail = node;
        cur->next = node;
        sz++;
        return true;
    }
    return false;
}

bool DoublyList::delHead() {
    if (!head) return false;
    DNode* t = head;
    head = head->next;
    if (head) head->prev = nullptr;
    else tail = nullptr;
    delete t;
    sz--;
    return true;
}

bool DoublyList::delTail() {
    if (!tail) return false;
    DNode* t = tail;
    tail = tail->prev;
    if (tail) tail->next = nullptr;
    else head = nullptr;
    delete t;
    sz--;
    return true;
}

bool DoublyList::delValue(const std::string& val) {
    DNode* cur = head;
    while (cur && cur->val != val) cur = cur->next;
    if (cur) {
        if (cur->prev) cur->prev->next = cur->next;
        else head = cur->next;
        if (cur->next) cur->next->prev = cur->prev;
        else tail = cur->prev;
        delete cur;
        sz--;
        return true;
    }
    return false;
}

bool DoublyList::delBefore(const std::string& ref) {
    DNode* cur = head;
    while (cur && cur->val != ref) cur = cur->next;
    if (cur && cur->prev) {
        DNode* t = cur->prev;
        if (t->prev) t->prev->next = cur;
        else head = cur;
        cur->prev = t->prev;
        delete t;
        sz--;
        return true;
    }
    return false;
}

bool DoublyList::delAfter(const std::string& ref) {
    DNode* cur = head;
    while (cur && cur->val != ref) cur = cur->next;
    if (cur && cur->next) {
        DNode* t = cur->next;
        cur->next = t->next;
        if (t->next) t->next->prev = cur;
        else tail = cur;
        delete t;
        sz--;
        return true;
    }
    return false;
}

std::string DoublyList::getHead() const { return head ? head->val : "EMPTY"; }
std::string DoublyList::getTail() const { return tail ? tail->val : "EMPTY"; }

std::string DoublyList::getIndex(int idx) const {
    if (idx < 0 || idx >= sz) return "ERROR";
    DNode* cur = head;
    for (int i = 0; i < idx; ++i) cur = cur->next;
    return cur->val;
}

int DoublyList::search(const std::string& val) const {
    DNode* cur = head;
    int i = 0;
    while (cur) {
        if (cur->val == val) return i;
        cur = cur->next;
        i++;
    }
    return -1;
}

int DoublyList::getSize() const { return sz; }

void DoublyList::print() const {
    for (DNode* cur = head; cur; cur = cur->next) {
        std::cout << cur->val << " ";
    }
    std::cout << "\n";
}

void DoublyList::printReverse() const {
    for (DNode* cur = tail; cur; cur = cur->prev) {
        std::cout << cur->val << " ";
    }
    std::cout << "\n";
}

void DoublyList::serializeText(const std::string& filename) const {
    std::ofstream out(filename);
    out << sz << "\n";
    for (DNode* cur = head; cur; cur = cur->next) out << cur->val << "\n";
    out.close();
}

void DoublyList::deserializeText(const std::string& filename) {
    std::ifstream in(filename);
    while (head) { DNode* t = head; head = head->next; delete t; }
    tail = nullptr; sz = 0;
    int n; in >> n;
    for (int i = 0; i < n; ++i) { std::string s; in >> s; pushTail(s); }
    in.close();
}

void DoublyList::serializeBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    out.write(reinterpret_cast<const char*>(&sz), sizeof(int));
    for (DNode* cur = head; cur; cur = cur->next) {
        int len = cur->val.length();
        out.write(reinterpret_cast<const char*>(&len), sizeof(int));
        out.write(cur->val.c_str(), len);
    }
    out.close();
}

void DoublyList::deserializeBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    while (head) { DNode* t = head; head = head->next; delete t; }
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