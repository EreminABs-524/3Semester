#include "../include/Queue.h"
#include <fstream>
QNode::QNode(const std::string& v) : val(v), next(nullptr) {}

Queue::Queue() : head(nullptr), tail(nullptr), sz(0) {}

Queue::~Queue() {
    while (head) {
        QNode* t = head;
        head = head->next;
        delete t;
    }
}

void Queue::push(const std::string& val) {
    QNode* node = new QNode(val);
    if (!head) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    sz++;
}

std::string Queue::pop() {
    if (!head) return "EMPTY";
    QNode* t = head;
    std::string v = head->val;
    head = head->next;
    if (!head) tail = nullptr;
    delete t;
    sz--;
    return v;
}

std::string Queue::front() const {
    return head ? head->val : "EMPTY";
}

bool Queue::empty() const { return head == nullptr; }
int Queue::getSize() const { return sz; }

void Queue::print() const {
    for (QNode* cur = head; cur; cur = cur->next) {
        std::cout << cur->val << " ";
    }
    std::cout << "\n";
}

void Queue::serializeText(const std::string& filename) const {
    std::ofstream out(filename);
    out << sz << "\n";
    for (QNode* cur = head; cur; cur = cur->next) out << cur->val << "\n";
    out.close();
}

void Queue::deserializeText(const std::string& filename) {
    std::ifstream in(filename);
    while (head) { QNode* t = head; head = head->next; delete t; }
    tail = nullptr; sz = 0;
    int n; in >> n;
    for (int i = 0; i < n; ++i) { std::string s; in >> s; push(s); }
    in.close();
}

void Queue::serializeBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    out.write(reinterpret_cast<const char*>(&sz), sizeof(int));
    for (QNode* cur = head; cur; cur = cur->next) {
        int len = cur->val.length();
        out.write(reinterpret_cast<const char*>(&len), sizeof(int));
        out.write(cur->val.c_str(), len);
    }
    out.close();
}

void Queue::deserializeBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    while (head) { QNode* t = head; head = head->next; delete t; }
    tail = nullptr; sz = 0;
    int n; in.read(reinterpret_cast<char*>(&n), sizeof(int));
    for (int i = 0; i < n; ++i) {
        int len; in.read(reinterpret_cast<char*>(&len), sizeof(int));
        char* buf = new char[len]; in.read(buf, len);
        push(std::string(buf, len));
        delete[] buf;
    }
    in.close();
}